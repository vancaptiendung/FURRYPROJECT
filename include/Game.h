#ifndef GAME_H
#define GAME_H

#include <GL/glew.h>
#include <SDL2/SDL.h>
#include <glm/glm.hpp>
#include "Camera.h"
#include "Terrain.h"
#include "Skybox.h"
#include "Cube.h"
#include "Room.h"
#include "Player.h"

class Game
{
public:
    Game(int width = 1280, int height = 720, const std::string& title = "3D Engine");
    ~Game();

    bool init();
    void run();
    void shutdown();

private:
    int WindowWidth;
    int WindowHeight;
    std::string WindowTitle;

    SDL_Window* window;
    SDL_GLContext glContext;
    Player* Character;

    Camera camera;
    Terrain* terrain;
    Skybox* skybox;
    Cube* cube;
    Cube* sunCube;
    Room* room;
    glm::vec3 lightPos;
    // Shadow map resources
    GLuint depthMapFBO;
    GLuint depthMap;
    const unsigned int SHADOW_WIDTH = 4096, SHADOW_HEIGHT = 4096;
    glm::mat4 lightSpaceMatrix;

    bool isRunning;
    bool showMenu;
    bool debugWireframe;
    bool debugDisableCull;
    float lastFrameTime;
    float deltaTime;
    Shader* depthShader;
    Shader* sunShader;

    // Input handling
    void handleInput();
    void update(float deltaTime);
    void render();

    // Helper methods
    bool initSDL();
    bool initOpenGL();
    void enableDebugOutput();
};

#endif
