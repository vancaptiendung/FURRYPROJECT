#ifndef TERRAIN_H
#define TERRAIN_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>
#include "Shader.h"

class Terrain
{
public:
    Terrain(float size = 100.0f, float gridSpacing = 1.0f);
    ~Terrain();

    void render(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPos);
    void render(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& cameraPos, const glm::vec3& lightPos,
                const glm::mat4& lightSpaceMatrix, GLuint shadowMapTexture);

    // Depth-only render for shadow map
    void renderDepth(const Shader& depthShader, const glm::mat4& lightSpace) const;

private:
    GLuint VAO, VBO, EBO;
    GLuint indexCount;
    float Size;
    float GridSpacing;
    Shader terrainShader;

    void setupMesh();
};

#endif
