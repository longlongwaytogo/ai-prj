#pragma once
#include "core/common.h"
#include <vector>

class Grid {
public:
    Grid(float size = 10.0f, int divisions = 10);
    ~Grid();

    void draw(class Shader& shader);
    void setColor(const Vec3& color) { this->color = color; }

private:
    GLuint VAO;
    GLuint VBO;
    std::vector<float> vertices;
    float size;
    int divisions;
    Vec3 color;

    void generateGrid();
    void setupBuffers();
};