#include "loader/model_loader.h"
#include "renderer/shader.h"
#include <stb_image.h>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

Model::Model()
    : bboxMin(Vec3(FLT_MAX))
    , bboxMax(Vec3(-FLT_MAX))
    , bboxValid(false)
{
}

Model::~Model() {
    clear();
}

void Model::clear() {
    meshes.clear();
    for (auto& pair : texturesLoaded) {
        glDeleteTextures(1, &pair.second);
    }
    texturesLoaded.clear();
    bboxMin = Vec3(FLT_MAX);
    bboxMax = Vec3(-FLT_MAX);
    bboxValid = false;
}

bool Model::loadFromFile(const std::string& path) {
    clear();

    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path,
        aiProcess_Triangulate |
        aiProcess_FlipUVs |
        aiProcess_CalcTangentSpace |
        aiProcess_GenNormals |
        aiProcess_OptimizeMeshes |
        aiProcess_JoinIdenticalVertices);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cerr << "Assimp Error: " << importer.GetErrorString() << std::endl;
        return false;
    }

    filePath = path;
    directory = fs::path(path).parent_path().string();

    processNode(scene->mRootNode, scene);

    std::cout << "Loaded model: " << path << std::endl;
    std::cout << "  Meshes: " << meshes.size() << std::endl;
    std::cout << "  Vertices: " << getVertexCount() << std::endl;
    std::cout << "  Triangles: " << getTriangleCount() << std::endl;

    return true;
}

void Model::processNode(aiNode* node, const aiScene* scene) {
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        auto newMesh = processMesh(mesh, scene);
        if (newMesh) {
            meshes.push_back(std::move(newMesh));
        }
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene);
    }
}

std::unique_ptr<Mesh> Model::processMesh(aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    Material material;

    material.ambient = Vec3(0.1f);
    material.diffuse = Vec3(0.8f);
    material.specular = Vec3(0.5f);
    material.shininess = 32.0f;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;

        vertex.position = Vec3(
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z);

        updateBoundingBox(vertex.position);

        if (mesh->HasNormals()) {
            vertex.normal = Vec3(
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z);
        }

        if (mesh->mTextureCoords[0]) {
            vertex.texCoords = Vec2(
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y);
        } else {
            vertex.texCoords = Vec2(0.0f);
        }

        if (mesh->mTangents) {
            vertex.tangent = Vec3(
                mesh->mTangents[i].x,
                mesh->mTangents[i].y,
                mesh->mTangents[i].z);
        }

        if (mesh->mBitangents) {
            vertex.bitangent = Vec3(
                mesh->mBitangents[i].x,
                mesh->mBitangents[i].y,
                mesh->mBitangents[i].z);
        }

        vertices.push_back(vertex);
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        for (unsigned int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    if (mesh->mMaterialIndex >= 0) {
        aiMaterial* aiMat = scene->mMaterials[mesh->mMaterialIndex];

        aiColor3D color;
        if (AI_SUCCESS == aiMat->Get(AI_MATKEY_COLOR_AMBIENT, color)) {
            material.ambient = Vec3(color.r, color.g, color.b);
        }
        if (AI_SUCCESS == aiMat->Get(AI_MATKEY_COLOR_DIFFUSE, color)) {
            material.diffuse = Vec3(color.r, color.g, color.b);
        }
        if (AI_SUCCESS == aiMat->Get(AI_MATKEY_COLOR_SPECULAR, color)) {
            material.specular = Vec3(color.r, color.g, color.b);
        }
        float shininess;
        if (AI_SUCCESS == aiMat->Get(AI_MATKEY_SHININESS, shininess)) {
            material.shininess = shininess;
        }

        auto diffuseMaps = loadMaterialTextures(aiMat, aiTextureType_DIFFUSE, "texture_diffuse");
        auto specularMaps = loadMaterialTextures(aiMat, aiTextureType_SPECULAR, "texture_specular");

        material.textures.insert(material.textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        material.textures.insert(material.textures.end(), specularMaps.begin(), specularMaps.end());
    }

    return std::make_unique<Mesh>(vertices, indices, material);
}

std::vector<Texture> Model::loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName) {
    std::vector<Texture> textures;

    for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;
        mat->GetTexture(type, i, &str);

        std::string path = directory + "/" + str.C_Str();

        if (texturesLoaded.find(path) != texturesLoaded.end()) {
            Texture texture;
            texture.id = texturesLoaded[path];
            texture.type = typeName;
            texture.path = path;
            textures.push_back(texture);
        } else {
            GLuint textureID = textureFromFile(path);
            if (textureID != 0) {
                Texture texture;
                texture.id = textureID;
                texture.type = typeName;
                texture.path = path;
                textures.push_back(texture);
                texturesLoaded[path] = textureID;
            }
        }
    }

    return textures;
}

GLuint Model::textureFromFile(const std::string& path) {
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrComponents, 0);

    if (data) {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    } else {
        std::cerr << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
        return 0;
    }

    return textureID;
}

void Model::draw(Shader& shader) const {
    for (const auto& mesh : meshes) {
        mesh->draw(shader);
    }
}

std::string Model::getFileName() const {
    size_t lastSlash = filePath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        return filePath.substr(lastSlash + 1);
    }
    return filePath;
}

float Model::getBoundingRadius() const {
    return glm::length(bboxMax - bboxMin) * 0.5f;
}

size_t Model::getVertexCount() const {
    size_t count = 0;
    for (const auto& mesh : meshes) {
        count += mesh->getVertices().size();
    }
    return count;
}

size_t Model::getTriangleCount() const {
    size_t count = 0;
    for (const auto& mesh : meshes) {
        count += mesh->getIndices().size() / 3;
    }
    return count;
}

void Model::updateBoundingBox(const Vec3& point) {
    bboxMin = glm::min(bboxMin, point);
    bboxMax = glm::max(bboxMax, point);
    bboxValid = true;
}