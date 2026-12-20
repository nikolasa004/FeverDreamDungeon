#include "Model3D.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <vector>
#include <iostream>
#include <limits>
#include <algorithm>

bool Model3D::load(const std::string& path)
{
    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_JoinIdenticalVertices | aiProcess_PreTransformVertices | aiProcess_FlipUVs);
    if (!scene || scene->mNumMeshes == 0)
    {
        std::cerr << "Model loading error: "<< importer.GetErrorString() << std::endl;
        return false;
    }

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 minPos(std::numeric_limits<float>::max());
    glm::vec3 maxPos(std::numeric_limits<float>::lowest());

    for (unsigned int m = 0; m < scene->mNumMeshes; ++m)
    {
        const aiMesh* mesh = scene->mMeshes[m];

        unsigned int offset = static_cast<unsigned int>(vertices.size() / 5);

        for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
        {
            glm::vec3 pos(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

            float u = 0.0f;
            float v = 0.0f;

            if (mesh->HasTextureCoords(0))
            {
                u = mesh->mTextureCoords[0][i].x;
                v = mesh->mTextureCoords[0][i].y;
            }

            vertices.push_back(pos.x);
            vertices.push_back(pos.y);
            vertices.push_back(pos.z);
            vertices.push_back(u);
            vertices.push_back(v);

            minPos = glm::min(minPos, pos);
            maxPos = glm::max(maxPos, pos);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
        {
            const aiFace& face = mesh->mFaces[i];
            if (face.mNumIndices != 3)
                continue;

            for (unsigned int j = 0; j < 3; ++j)
            {
                indices.push_back(offset + face.mIndices[j]);
            }
        }
    }

    if (vertices.empty() || indices.empty())
        return false;

    m_center = (minPos + maxPos) * 0.5f;
    glm::vec3 dimensions = maxPos - minPos;

    float longest = std::max({dimensions.x, dimensions.y, dimensions.z});
    if (longest <= 0.00001f)
        return false;

    m_scale = 0.5f / longest;
    m_indexCount = static_cast<GLsizei>(indices.size());

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    std::cout << "Model loaded: " << path << std::endl;
    std::cout << "Vertices: " << vertices.size() / 5 << ", triangles: " << indices.size() / 3 << std::endl;

    return true;
}

void Model3D::draw() const
{
    if (m_vao == 0 || m_indexCount == 0)
        return;

    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Model3D::destroy()
{
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
    glDeleteBuffers(1, &m_ebo);

    m_vao = m_vbo = m_ebo = 0;
    m_indexCount = 0;
}
