#pragma once
#include "core/common.h"
#include "renderer/mesh.h"
#include <vector>
#include <string>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class Model {
public:
    Model();
    ~Model();

    bool loadFromFile(const std::string& path);
    void draw(class Shader& shader) const;
    void clear();

    bool isLoaded() const { return !meshes.empty(); }
    std::string getFilePath() const { return filePath; }
    std::string getFileName() const;

    Vec3 getBoundingBoxMin() const { return bboxMin; }
    Vec3 getBoundingBoxMax() const { return bboxMax; }
    Vec3 getCenter() const { return (bboxMin + bboxMax) * 0.5f; }
    float getBoundingRadius() const;

    size_t getMeshCount() const { return meshes.size(); }
    size_t getVertexCount() const;
    size_t getTriangleCount() const;

private:
    void processNode(aiNode* node, const aiScene* scene);
    std::unique_ptr<Mesh> processMesh(aiMesh* mesh, const aiScene* scene);
    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName);
    GLuint textureFromFile(const std::string& path);

    std::vector<std::unique_ptr<Mesh>> meshes;
    std::string filePath;
    std::string directory;
    std::unordered_map<std::string, GLuint> texturesLoaded;

    Vec3 bboxMin;
    Vec3 bboxMax;
    bool bboxValid;

    void updateBoundingBox(const Vec3& point);
};