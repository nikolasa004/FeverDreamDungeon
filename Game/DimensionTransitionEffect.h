#pragma once

#include <GL/glew.h>

class DimensionTransitionEffect
{
private:
    GLuint m_fbo = 0;
    GLuint m_color = 0;
    GLuint m_depth = 0;
    GLuint m_vao = 0;
    GLuint m_program = 0;

    int m_width = 0;
    int m_height = 0;

    static GLuint compile(GLenum type, const char* code);
public:
    void init(int width, int height);
    void begin(bool active);
    void present(bool active, float distortion, float eyeScale, float eyeOpen, float pupilRadius, float time);
    void destroy();
};
