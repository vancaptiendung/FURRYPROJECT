#include "Cube.h"
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

Cube::Cube(glm::vec3 position, float size)
    : Position(position), Size(size),
      cubeShader("shaders/cube.vert", "shaders/cube.frag")
{
    setupMesh();
}

Cube::~Cube()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Cube::setupMesh()
{
    // Cube vertices with normals
    float s = Size / 2.0f;
    
    std::vector<float> vertices = {
        // Position           Normal
        // Front face
        -s, -s,  s,         0.0f,  0.0f,  1.0f,
         s, -s,  s,         0.0f,  0.0f,  1.0f,
         s,  s,  s,         0.0f,  0.0f,  1.0f,
        -s,  s,  s,         0.0f,  0.0f,  1.0f,

        // Back face
        -s, -s, -s,         0.0f,  0.0f, -1.0f,
         s, -s, -s,         0.0f,  0.0f, -1.0f,
         s,  s, -s,         0.0f,  0.0f, -1.0f,
        -s,  s, -s,         0.0f,  0.0f, -1.0f,

        // Top face
        -s,  s, -s,         0.0f,  1.0f,  0.0f,
         s,  s, -s,         0.0f,  1.0f,  0.0f,
         s,  s,  s,         0.0f,  1.0f,  0.0f,
        -s,  s,  s,         0.0f,  1.0f,  0.0f,

        // Bottom face
        -s, -s, -s,         0.0f, -1.0f,  0.0f,
         s, -s, -s,         0.0f, -1.0f,  0.0f,
         s, -s,  s,         0.0f, -1.0f,  0.0f,
        -s, -s,  s,         0.0f, -1.0f,  0.0f,

        // Right face
         s, -s, -s,         1.0f,  0.0f,  0.0f,
         s,  s, -s,         1.0f,  0.0f,  0.0f,
         s,  s,  s,         1.0f,  0.0f,  0.0f,
         s, -s,  s,         1.0f,  0.0f,  0.0f,

        // Left face
        -s, -s, -s,        -1.0f,  0.0f,  0.0f,
        -s,  s, -s,        -1.0f,  0.0f,  0.0f,
        -s,  s,  s,        -1.0f,  0.0f,  0.0f,
        -s, -s,  s,        -1.0f,  0.0f,  0.0f,
    };

    std::vector<unsigned int> indices = {
        0, 1, 2, 0, 2, 3,       // Front
        4, 6, 5, 4, 7, 6,       // Back
        8, 11, 10, 8, 10, 9,    // Top (CCW from above)
        12, 13, 14, 12, 14, 15, // Bottom (CW from below)
        16, 17, 18, 16, 18, 19, // Right
        20, 22, 21, 20, 23, 22  // Left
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
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Cube::render(const glm::mat4& view, const glm::mat4& projection, 
                  const glm::vec3& lightPos, const glm::vec3& viewPos,
                  const glm::mat4& lightSpaceMatrix, GLuint shadowMapTexture)
{
    static bool firstRenderLogged = false;
    if (!firstRenderLogged)
    {
        firstRenderLogged = true;
        std::cout << "[Cube] render() called. Position: " << Position.x << ", " << Position.y << ", " << Position.z << std::endl;
    }
    cubeShader.use();

    glm::mat4 model = glm::translate(glm::mat4(1.0f), Position);
    
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    
    cubeShader.setMat4("model", model);
    cubeShader.setMat4("view", view);
    cubeShader.setMat4("projection", projection);
    cubeShader.setMat3("normalMatrix", normalMatrix);
    cubeShader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
    
    cubeShader.setVec3("lightPos", lightPos);
    cubeShader.setVec3("viewPos", viewPos);
    cubeShader.setVec3("objectColor", glm::vec3(1.0f, 0.5f, 0.31f));  // Orange
    cubeShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, shadowMapTexture);
    cubeShader.setInt("shadowMap", 0);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Cube::draw() const
{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Cube::renderDepth(const Shader& depthShader, const glm::mat4& lightSpace) const
{
    // Use the provided depth shader to render cube's depth
    const_cast<Shader&>(depthShader).use();
    glm::mat4 model = glm::translate(glm::mat4(1.0f), Position);
    const_cast<Shader&>(depthShader).setMat4("model", model);
    const_cast<Shader&>(depthShader).setMat4("lightSpaceMatrix", lightSpace);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
