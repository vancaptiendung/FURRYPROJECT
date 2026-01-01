#ifndef ROOM_H
#define ROOM_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Shader.h"

class Room
{
public:
    Room(float size = 10.0f);
    ~Room();

    void render(const glm::mat4& view, const glm::mat4& projection,
                  const glm::vec3& lightPos, const glm::vec3& viewPos,
                  const glm::mat4& lightSpaceMatrix, GLuint shadowMap);

    void renderDepth(const Shader& depthShader, const glm::mat4& lightSpace) const;

private:
    GLuint VAO, VBO, EBO;
    size_t indexCount;
    Shader shader;
    glm::vec3 position;
    float size;
    void setupMesh();
};

#endif
