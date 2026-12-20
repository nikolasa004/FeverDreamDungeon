#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class Model3D
{
private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;

    GLsizei m_indexCount = 0;

    glm::vec3 m_center{ 0.0f };
    float m_scale = 1.0f;

public:
    bool load(const std::string& path);
    void draw() const;
    void destroy();

    glm::vec3 getCenter() const
    {
        return m_center;
    }

    float getScale() const
    {
        return m_scale;
    }
};
