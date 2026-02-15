#pragma once
#include "core/common.h"
#include <vector>
#include <string>

struct Vertex {
    Vec3 position;
    Vec3 normal;
    Vec2 texCoords;
    Vec3 tangent;
    Vec3 bitangent;
};

struct Texture {
    GLuint id;
    std::string type;
    std::string path;
};

struct Material {
    Vec3 ambient;
    Vec3 diffuse;
    Vec3 specular;
    float shininess;
    std::vector<Texture> textures;
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices,
         const std::vector<GLuint>& indices,
         const Material& material);
    ~Mesh();

    void draw(class Shader& shader) const;
    void setupMesh();

    const std::vector<Vertex>& getVertices() const { return vertices; }
    const std::vector<GLuint>& getIndices() const { return indices; }

private:
    std::vector<Vertex> vertices;
    std::vector<GLuint> indices;
    Material material;

    GLuint VAO;
    GLuint VBO;
    GLuint EBO;
};