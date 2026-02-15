#pragma once
#include "core/common.h"
#include <memory>

class Shader {
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    void use() const;
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec2(const std::string& name, const Vec2& value) const;
    void setVec3(const std::string& name, const Vec3& value) const;
    void setVec4(const std::string& name, const Vec4& value) const;
    void setMat4(const std::string& name, const Mat4& value) const;

    GLuint getID() const { return programID; }

private:
    GLuint programID;

    std::string loadShaderFromFile(const std::string& path);
    GLuint compileShader(const std::string& source, GLenum type);
    void checkCompileErrors(GLuint shader, const std::string& type);
    void checkLinkErrors(GLuint program);
};