#include "renderer/grid.h"
#include "renderer/shader.h"

Grid::Grid(float size, int divisions)
    : VAO(0)
    , VBO(0)
    , size(size)
    , divisions(divisions)
    , color(Vec3(0.5f, 0.5f, 0.5f))
{
    generateGrid();
    setupBuffers();
}

Grid::~Grid() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Grid::generateGrid() {
    float step = size / divisions;
    float halfSize = size / 2.0f;

    for (int i = 0; i <= divisions; ++i) {
        float pos = -halfSize + i * step;

        vertices.push_back(pos);
        vertices.push_back(0.0f);
        vertices.push_back(-halfSize);
        vertices.push_back(pos);
        vertices.push_back(0.0f);
        vertices.push_back(halfSize);

        vertices.push_back(-halfSize);
        vertices.push_back(0.0f);
        vertices.push_back(pos);
        vertices.push_back(halfSize);
        vertices.push_back(0.0f);
        vertices.push_back(pos);
    }
}

void Grid::setupBuffers() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    glBindVertexArray(0);
}

void Grid::draw(Shader& shader) {
    shader.setVec3("gridColor", color);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(vertices.size() / 3));
    glBindVertexArray(0);
}