#include "Game.h"
#include <iostream>

int main(int argc, char* argv[])
{
    Game game(1280, 720, "3D Graphics Engine - SDL2 + OpenGL");

    if (!game.init())
    {
        std::cerr << "Failed to initialize game!" << std::endl;
        return -1;
    }

    game.run();
    game.shutdown();

    return 0;
}
