#ifndef CUBE_H
#define CUBE_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include "Shader.h"

class Cube
{
public:
    Cube(glm::vec3 position = glm::vec3(0.0f, 1.0f, 0.0f), float size = 1.0f);
    ~Cube();

    void render(const glm::mat4& view, const glm::mat4& projection, 
                const glm::vec3& lightPos, const glm::vec3& viewPos,
                const glm::mat4& lightSpaceMatrix, GLuint shadowMapTexture);

    // Render depth-only for shadow map
    void renderDepth(const Shader& depthShader, const glm::mat4& lightSpace) const;
    
    // Draw the cube's mesh (for rendering with external shaders)
    void draw() const;

    void setPosition(const glm::vec3& pos) { Position = pos; }
    glm::vec3 getPosition() const { return Position; }

private:
    GLuint VAO, VBO, EBO;
    GLuint indexCount;
    glm::vec3 Position;
    float Size;
    Shader cubeShader;

    void setupMesh();
};

#endif
