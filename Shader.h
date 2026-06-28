#pragma once
#include <glad/glad.h>

class Shader {
public:
    unsigned int id;

    Shader(const char* vertPath, const char* fragPath);
    ~Shader();

    void use() const;
    void setMat4(const char* name, const float* matrix) const;
};
