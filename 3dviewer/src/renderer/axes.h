#pragma once
#include "core/common.h"

class Axes {
public:
    Axes(float length = 1.0f);
    ~Axes();

    void draw(class Shader& shader);
    float getLength() const { return length; }

private:
    GLuint VAO;
    GLuint VBO;
    float length;

    void setupBuffers();
};
