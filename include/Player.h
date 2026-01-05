#ifndef PLAYER_H
#define PLAYER_H
#include "Camera.h"
#include "Cube.h"
#include "Shader.h"

class Player{
public:
    Player();
    ~Player();

    void render();
private:
    Camera* camera;
    Cube* characterModel;
};

#endif