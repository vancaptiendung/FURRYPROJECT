#include "Terrain.h"
#include <glm/gtc/matrix_transform.hpp>

Terrain::Terrain(float size, float gridSpacing)
    : Size(size), GridSpacing(gridSpacing),
      terrainShader("shaders/terrain.vert", "shaders/terrain.frag")
{
    setupMesh();
}

Terrain::~Terrain()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Terrain::setupMesh()
{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    // Create a simple quad (large flat plane) slightly below y=0 to avoid z-fighting
    float halfSize = Size / 2.0f;
    vertices = {
        -halfSize, -1.0f, -halfSize,  // Bottom-left
        halfSize,  -1.0f, -halfSize,  // Bottom-right
        halfSize,  -1.0f, halfSize,   // Top-right
        -halfSize, -1.0f, halfSize    // Top-left
    };

    indices = {
        0, 1, 2,  // First triangle
        0, 2, 3   // Second triangle
    };

    indexCount = indices.size();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Terrain::render(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPos)
{
    // Deprecated signature; should call the shadow-aware overload
    render(view, projection, cameraPos, glm::vec3(0.0f), glm::mat4(1.0f), 0);
}

void Terrain::render(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPos, const glm::vec3& lightPos,
                     const glm::mat4& lightSpaceMatrix, GLuint shadowMapTexture)
{
    terrainShader.use();

    glm::mat4 model = glm::mat4(1.0f);
    terrainShader.setMat4("model", model);
    terrainShader.setMat4("view", view);
    terrainShader.setMat4("projection", projection);
    terrainShader.setVec3("cameraPos", cameraPos);
    terrainShader.setVec3("lightPos", lightPos);
    terrainShader.setFloat("gridSize", Size);
    terrainShader.setFloat("gridSpacing", GridSpacing);

    terrainShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, shadowMapTexture);
    terrainShader.setInt("shadowMap", 0);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Terrain::renderDepth(const Shader& depthShader, const glm::mat4& lightSpace) const
{
    const_cast<Shader&>(depthShader).use();
    const_cast<Shader&>(depthShader).setMat4("model", glm::mat4(1.0f));
    const_cast<Shader&>(depthShader).setMat4("lightSpaceMatrix", lightSpace);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
