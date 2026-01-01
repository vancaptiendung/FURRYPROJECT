#include "Room.h"
#include <vector>
#include <glm/gtc/matrix_transform.hpp>

Room::Room(float size)
    : VAO(0), VBO(0), EBO(0), shader("shaders/cube.vert", "shaders/cube.frag"), position(0.0f), size(size)
{
    setupMesh();
}

Room::~Room()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Room::setupMesh()
{
    // Create a simple corner room: floor + back wall + left wall
    // Normals face INWARD (so they are visible when viewed from inside with culling enabled)
    float s = size;

    std::vector<float> vertices = {
            // === FLOOR (y=0) - normal (0,1,0) pointing up ===
            // Triangle 1 (CCW from above)
                -s, 0.0f, -s,   0.0f, 1.0f, 0.0f,
                 s, 0.0f,  s,   0.0f, 1.0f, 0.0f,
                 s, 0.0f, -s,   0.0f, 1.0f, 0.0f,
            // Triangle 2 (CCW from above)
                -s, 0.0f, -s,   0.0f, 1.0f, 0.0f,
                -s, 0.0f,  s,   0.0f, 1.0f, 0.0f,
                 s, 0.0f,  s,   0.0f, 1.0f, 0.0f,
        // === BACK WALL (z=-s) - normal (0,0,1) pointing inward ===
        // Triangle 1
        -s, 0.0f, -s,   0.0f, 0.0f, 1.0f,
         s, 0.0f, -s,   0.0f, 0.0f, 1.0f,
         s,  s,   -s,   0.0f, 0.0f, 1.0f,
        // Triangle 2
        -s, 0.0f, -s,   0.0f, 0.0f, 1.0f,
         s,  s,   -s,   0.0f, 0.0f, 1.0f,
        -s,  s,   -s,   0.0f, 0.0f, 1.0f,

        // === LEFT WALL (x=-s) - normal (1,0,0) pointing inward ===
        // Triangle 1
        -s, 0.0f,  s,   1.0f, 0.0f, 0.0f,
        -s, 0.0f, -s,   1.0f, 0.0f, 0.0f,
        -s,  s,   -s,   1.0f, 0.0f, 0.0f,
        // Triangle 2
        -s, 0.0f,  s,   1.0f, 0.0f, 0.0f,
        -s,  s,   -s,   1.0f, 0.0f, 0.0f,
        -s,  s,    s,   1.0f, 0.0f, 0.0f,
    };

    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < vertices.size() / 6; ++i) {
        indices.push_back(i);
    }

    indexCount = indices.size();

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Room::render(const glm::mat4& view, const glm::mat4& projection,
                  const glm::vec3& lightPos, const glm::vec3& viewPos,
                  const glm::mat4& lightSpaceMatrix, GLuint shadowMap)
{
    shader.use();
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
    shader.setMat4("model", model);
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setMat3("normalMatrix", normalMatrix);
    shader.setMat4("lightSpaceMatrix", lightSpaceMatrix);
    shader.setVec3("lightPos", lightPos);
    shader.setVec3("viewPos", viewPos);
    shader.setVec3("objectColor", glm::vec3(0.6f, 0.6f, 0.6f));
    shader.setVec3("lightColor", glm::vec3(1.0f,1.0f,1.0f));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, shadowMap);
    shader.setInt("shadowMap", 0);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Room::renderDepth(const Shader& depthShader, const glm::mat4& lightSpace) const
{
    const_cast<Shader&>(depthShader).use();
    glm::mat4 model = glm::mat4(1.0f);
    const_cast<Shader&>(depthShader).setMat4("model", model);
    const_cast<Shader&>(depthShader).setMat4("lightSpaceMatrix", lightSpace);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
