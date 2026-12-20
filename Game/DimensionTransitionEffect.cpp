#include "DimensionTransitionEffect.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    std::string readTransitionShader(const char* path)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            throw std::runtime_error(std::string("Cannot open transition shader: ") + path);
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
}

GLuint DimensionTransitionEffect::compile(GLenum type, const char* code)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &code, nullptr);
    glCompileShader(shader);

    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);

    if (!ok)
    {
        char log[4096]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);

        throw std::runtime_error(std::string("Transition shader: ") + log);
    }

    return shader;
}

void DimensionTransitionEffect::init(int width, int height)
{
    m_width = width;
    m_height = height;

    const std::string vertexSource = readTransitionShader("transition.vert");
    const std::string fragmentSource = readTransitionShader("transition.frag");

    GLuint vs = compile(GL_VERTEX_SHADER, vertexSource.c_str());
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragmentSource.c_str());

    m_program = glCreateProgram();
    glAttachShader(m_program, vs);
    glAttachShader(m_program, fs);
    glLinkProgram(m_program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = GL_FALSE;
    glGetProgramiv(m_program, GL_LINK_STATUS, &linked);

    if (!linked)
    {
        char log[4096]{};
        glGetProgramInfoLog(m_program, sizeof(log), nullptr, log);

        throw std::runtime_error(std::string("Transition program: ") + log);
    }

    glGenVertexArrays(1, &m_vao);
    glGenFramebuffers(1, &m_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);

    glGenTextures(1, &m_color);
    glBindTexture(GL_TEXTURE_2D, m_color);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_color, 0);

    glGenRenderbuffers(1, &m_depth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_depth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_width, m_height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_depth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        throw std::runtime_error("Transition framebuffer incomplete!");
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void DimensionTransitionEffect::begin(bool active)
{
    glBindFramebuffer(GL_FRAMEBUFFER, active ? m_fbo : 0);
    glViewport(0, 0, m_width, m_height);
}

void DimensionTransitionEffect::present(bool active, float distortion, float eyeScale, float eyeOpen, float pupilRadius, float time)
{
    if (!active)
        return;

    int phase = 1;

    if (pupilRadius > 0.0001f)
        phase = eyeOpen < 0.999f ? 3 : 4;
    else if (eyeScale > 0.0001f)
        phase = 2;

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, m_width, m_height);

    GLboolean wasDepth = glIsEnabled(GL_DEPTH_TEST);
    GLboolean wasBlend = glIsEnabled(GL_BLEND);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);

    glUseProgram(m_program);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_color);

    glUniform1i(glGetUniformLocation(m_program, "uScene"), 0);
    glUniform1i(glGetUniformLocation(m_program, "uPhase"), phase);
    glUniform1f(glGetUniformLocation(m_program, "uAspect"), float(m_width) / float(m_height));
    glUniform1f(glGetUniformLocation(m_program, "uTime"), time);
    glUniform1f(glGetUniformLocation(m_program, "uDistortion"), distortion);
    glUniform1f(glGetUniformLocation(m_program, "uEyeScale"), eyeScale);
    glUniform1f(glGetUniformLocation(m_program, "uEyeOpen"), eyeOpen);
    glUniform1f(glGetUniformLocation(m_program, "uIrisRadius"), pupilRadius);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    if (wasDepth)
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);

    if (wasBlend)
        glEnable(GL_BLEND);
    else
        glDisable(GL_BLEND);
}

void DimensionTransitionEffect::destroy()
{
    if (m_program)
        glDeleteProgram(m_program);

    if (m_vao)
        glDeleteVertexArrays(1, &m_vao);

    if (m_depth)
        glDeleteRenderbuffers(1, &m_depth);

    if (m_color)
        glDeleteTextures(1, &m_color);

    if (m_fbo)
        glDeleteFramebuffers(1, &m_fbo);

    m_program = m_vao = m_depth = m_color = m_fbo = 0;
}
