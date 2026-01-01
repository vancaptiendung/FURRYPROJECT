#ifndef SKYBOX_H
#define SKYBOX_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include "Shader.h"

class Skybox
{
public:
    Skybox(const std::string& resourcePath);
    ~Skybox();

    void render(const glm::mat4& view, const glm::mat4& projection);

private:
    GLuint VAO, VBO;
    GLuint cubemapTexture;
    Shader skyboxShader;

    void setupCube();
    GLuint loadCubemap(const std::string& resourcePath);
    GLuint loadTexture(const std::string& path);
};

#endif
