#include "Game.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>



Game::Game(int width, int height, const std::string& title)
    : WindowWidth(width), WindowHeight(height), WindowTitle(title),
      window(nullptr), glContext(nullptr), terrain(nullptr), skybox(nullptr), cube(nullptr), sunCube(nullptr), room(nullptr),
    isRunning(false), showMenu(false), debugWireframe(false), debugDisableCull(false), lastFrameTime(0.0f), deltaTime(0.0f),
      camera(glm::vec3(0.0f, 1.0f, 5.0f)), depthShader(nullptr), sunShader(nullptr)
{
}

Game::~Game()
{
    shutdown();
}

bool Game::init()
{
    if (!initSDL())
        return false;

    if (!initOpenGL())
        return false;

    // Load shaders
    sunShader = new Shader("shaders/sun.vert", "shaders/sun.frag");

    // Create terrain and skybox
    std::cout << "Initializing Terrain..." << std::endl;
    terrain = new Terrain(500.0f, 0.25f);  // Much larger, finer grid
    
    std::cout << "Loading Skybox from resources/skybox/" << std::endl;
    skybox = new Skybox("resources/skybox");
    
    std::cout << "Creating test Cube for lighting..." << std::endl;
    // Place test cube in the middle of the room for shadow testing, sitting on the floor
    cube = new Cube(glm::vec3(0.0f, 1.0f, 0.0f), 1.0f);
    // Create a small corner room (floor + two walls)
    room = new Room(6.0f);
    // Position light more overhead and centered for better shadows
    lightPos = glm::vec3(4.0f, 8.0f, 4.0f);
    
    // Setup shadow map framebuffer
    glGenFramebuffers(1, &depthMapFBO);
    glGenTextures(1, &depthMap);
    glBindTexture(GL_TEXTURE_2D, depthMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "ERROR::SHADOW:: Framebuffer not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Load depth shader
    // depthShader will be created on-demand in render() by local Shader variable
    
    std::cout << "\n✓ Engine initialized successfully!\n" << std::endl;

    isRunning = true;
    lastFrameTime = SDL_GetTicks() / 1000.0f;

    Character = new Player();

    return true;
}

bool Game::initSDL()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cerr << "Failed to initialize SDL2: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    window = SDL_CreateWindow(
        WindowTitle.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WindowWidth,
        WindowHeight,
        SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN
    );

    if (!window)
    {
        std::cerr << "Failed to create SDL window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    glContext = SDL_GL_CreateContext(window);
    if (!glContext)
    {
        std::cerr << "Failed to create OpenGL context: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return false;
    }

    SDL_GL_SetSwapInterval(1);  // Enable vsync
    SDL_SetRelativeMouseMode(SDL_TRUE);  // Lock and hide mouse
    SDL_SetWindowGrab(window, SDL_TRUE); // Force mouse to stay inside window

    return true;
}

bool Game::initOpenGL()
{
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW: " << glewGetErrorString(err) << std::endl;
        return false;
    }

    // Enable debugging if supported
    enableDebugOutput();

    glViewport(0, 0, WindowWidth, WindowHeight);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Lighter background to see black objects
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE); // Re-enable culling
    glCullFace(GL_BACK);

    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    return true;
}

void Game::enableDebugOutput()
{
    if (GLEW_KHR_debug)
    {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    }
}

void Game::run()
{
    while (isRunning)
    {
        float currentTime = SDL_GetTicks() / 1000.0f;
        deltaTime = currentTime - lastFrameTime;
        lastFrameTime = currentTime;
        // cube->setPosition(camera.Position - glm::vec3(0.0f, 1.0f, 0.0f)); // Keep cube just below camera

        handleInput();
        update(deltaTime);
        render();
    }
}

void Game::handleInput()
{
    SDL_Event event;
    const Uint8* keyState = SDL_GetKeyboardState(nullptr);

    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                isRunning = false;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE)
                {
                    showMenu = !showMenu;  // Toggle menu
                    if (showMenu)
                    {
                        std::cout << "\n╔════════════════════════════╗\n";
                        std::cout << "║         GAME MENU          ║\n";
                        std::cout << "╠════════════════════════════╣\n";
                        std::cout << "║  WASD  - Move             ║\n";
                        std::cout << "║  Mouse - Look around      ║\n";
                        std::cout << "║  Space - Jump             ║\n";
                        std::cout << "║  Q     - Quit             ║\n";
                        std::cout << "║  ESC   - Resume           ║\n";
                        std::cout << "╚════════════════════════════╝\n" << std::endl;
                    }
                }
                if (event.key.keysym.sym == SDLK_q && showMenu)
                {
                    isRunning = false;  // Quit from menu
                }

                if (event.key.keysym.sym == SDLK_F5){
                    camera.viewpointType += 1.0f;
                    camera.viewpointType %= 3;
                    camera.viewpointFar = 3.0f;
                }
                // Quick debug: press 'C' to move the test cube in front of the camera
                if (event.key.keysym.sym == SDLK_c && !showMenu)
                {
                    if (cube)
                    {
                        glm::vec3 forwardPos = camera.Position + camera.Front * 2.0f;
                        forwardPos.y = std::max(forwardPos.y, 0.5f); // keep it above ground
                        cube->setPosition(forwardPos);
                        std::cout << "[Debug] Moved cube to " << forwardPos.x << ", " << forwardPos.y << ", " << forwardPos.z << std::endl;
                    }
                }

                // Toggle wireframe (V)
                if (event.key.keysym.sym == SDLK_v && !showMenu)
                {
                    debugWireframe = !debugWireframe;
                    if (debugWireframe)
                        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                    else
                        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                    std::cout << "[Debug] Wireframe " << (debugWireframe ? "ON" : "OFF") << std::endl;
                }

                // Toggle face culling (X)
                if (event.key.keysym.sym == SDLK_x && !showMenu)
                {
                    debugDisableCull = !debugDisableCull;
                    if (debugDisableCull)
                        glDisable(GL_CULL_FACE);
                    else
                        glEnable(GL_CULL_FACE);
                    std::cout << "[Debug] Face culling " << (debugDisableCull ? "DISABLED" : "ENABLED") << std::endl;
                }
                if (event.key.keysym.sym == SDLK_SPACE && !showMenu)
                    camera.Jump();
                break;
            case SDL_MOUSEMOTION:
                if (!showMenu)  // Only look around when menu is closed
                    camera.ProcessMouseMovement(event.motion.xrel, -event.motion.yrel);
                break;
            case SDL_MOUSEBUTTONDOWN:
                // Re-lock mouse if user clicks window (in case focus was lost)
                if (!showMenu) {
                    SDL_SetRelativeMouseMode(SDL_TRUE);
                    SDL_SetWindowGrab(window, SDL_TRUE);
                }
                break;
            case SDL_MOUSEWHEEL:
                camera.viewpointFar += (float)(-event.wheel.y) * 0.5f;
                if (camera.viewpointFar > 6.0f)
                    camera.viewpointFar = 6.0f;
                if (camera.viewpointFar < 1.5f)
                    camera.viewpointFar = 1.5f;
        }
    }

    // Only process movement when menu is closed
    if (!showMenu)
    {
        if (keyState[SDL_SCANCODE_W])
            camera.ProcessKeyboard(FORWARD, deltaTime);
        if (keyState[SDL_SCANCODE_S])
            camera.ProcessKeyboard(BACKWARD, deltaTime);
        if (keyState[SDL_SCANCODE_A])
            camera.ProcessKeyboard(LEFT, deltaTime);
        if (keyState[SDL_SCANCODE_D])
            camera.ProcessKeyboard(RIGHT, deltaTime);
    }
}

void Game::update(float deltaTime)
{
    camera.UpdatePhysics(deltaTime);

    // Simple ground collision
    float playerHeight = 2.0f;
    camera.SetOnGround(camera.Position.y <= playerHeight, playerHeight);
}

void Game::render()
{
    // We'll render a shadow map first, then the scene using that map
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = camera.GetProjectionMatrix((float)WindowWidth / WindowHeight);

    // 1) Render scene from light's POV to create depth map
    float near_plane = 0.1f, far_plane = 50.0f;
    glm::mat4 lightProjection = glm::ortho(-15.0f, 15.0f, -15.0f, 15.0f, near_plane, far_plane);
    glm::mat4 lightView = glm::lookAt(lightPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    lightSpaceMatrix = lightProjection * lightView;

    // Load depth shader once
    if (!depthShader) {
        depthShader = new Shader("shaders/shadow.vert", "shaders/shadow.frag");
    }

    glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    depthShader->use();
    depthShader->setMat4("lightSpaceMatrix", lightSpaceMatrix);

    // Use polygon offset to help with shadow acne
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(4.0f, 4.0f);

    // Render depth of terrain, cube, and room
    terrain->renderDepth(*depthShader, lightSpaceMatrix);
    cube->renderDepth(*depthShader, lightSpaceMatrix);
    room->renderDepth(*depthShader, lightSpaceMatrix);

    glDisable(GL_POLYGON_OFFSET_FILL);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // 2) Render scene normally
    glViewport(0, 0, WindowWidth, WindowHeight);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Render skybox
    skybox->render(view, projection);

    // Render terrain, cube, and room with shadows
    terrain->render(view, projection, camera.Position, lightPos, lightSpaceMatrix, depthMap);
    cube->render(view, projection, lightPos, camera.Position, lightSpaceMatrix, depthMap);
    room->render(view, projection, lightPos, camera.Position, lightSpaceMatrix, depthMap);

    // Render the sun cube
    sunShader->use();
    sunShader->setMat4("projection", projection);
    sunShader->setMat4("view", view);
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, lightPos);
    model = glm::scale(model, glm::vec3(0.3f));
    sunShader->setMat4("model", model);
    cube->draw();

    Character->characterShader->use();

        // view/projection transformations
    Character->characterShader->setMat4("projection", projection);
    Character->characterShader->setMat4("view", view);

    // render the loaded model
    model = glm::mat4(1.0f);
    model = glm::translate(model, camera.Position - glm::vec3(0.0f, 1.0f, 0.0f)); // translate it down so it's at the center of the scene
    model = glm::scale(model, glm::vec3(1.25f));	// it's a bit too big for our scene, so scale it down
    // rotate to front of the player
    // std::cout<< camera.Yaw << std::endl;
    model = glm::rotate(model, glm::radians(-camera.Yaw + 90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    Character->characterShader->setMat4("model", model);
    if (camera.viewpointType != 0) Character->characterModel->Draw(*Character->characterShader);

    SDL_GL_SwapWindow(window);
}

void Game::shutdown()
{
    if (terrain)
    {
        delete terrain;
        terrain = nullptr;
    }
    if (skybox)
    {
        delete skybox;
        skybox = nullptr;
    }
    if (room)
    {
        delete room;
        room = nullptr;
    }
    if (cube)
    {
        delete cube;
        cube = nullptr;
    }
    if (sunShader)
    {
        delete sunShader;
        sunShader = nullptr;
    }

    if (glContext)
    {
        SDL_GL_DeleteContext(glContext);
        glContext = nullptr;
    }

    if (window)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();
}
