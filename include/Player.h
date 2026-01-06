#ifndef PLAYER_H
#define PLAYER_H
#include "Camera.h"
#include "Cube.h"
#include "Shader.h"
#include "model.h"

class Player{
public:
    Player() {
        characterModel = new Model("resources/models/furryW/wolfchitsae.obj");
        characterShader = new Shader("shaders/model.vert", "shaders/model.frag");
    }
    ~Player() {
        delete characterModel;
        delete characterShader;
    }
    Model* characterModel;
    Shader* characterShader;
};

#endif