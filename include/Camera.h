#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

// Defines several possible options for camera movement
enum Camera_Movement
{
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    UP,
    DOWN
};

// Default camera values
const float YAW = -90.0f;
const float PITCH = 0.0f;
const float SPEED = 5.0f;
const float SENSITIVITY = 0.1f;
const float MAX_PITCH = 89.0f;
const float GRAVITY = -9.81f;
const float JUMP_FORCE = 10.0f;

class Camera
{
public:
    // Camera Attributes
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;

    // Euler Angles
    float Yaw;
    float Pitch;

    float viewpointFar = 3.0f;
    int viewpointType = 0; // 0: third-person, 1: first-person 2: cinematic

    // Camera options
    float MovementSpeed;
    float MouseSensitivity;
    float MaxPitch;

    // Physics
    glm::vec3 Velocity;
    bool IsOnGround;
    float GravityAcceleration;

    // Constructor with vectors
    Camera(glm::vec3 position = glm::vec3(0.0f, 2.0f, 0.0f),
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
           float yaw = YAW,
           float pitch = PITCH);

    // Constructor with scalar values
    Camera(float posX, float posY, float posZ,
           float upX, float upY, float upZ,
           float yaw, float pitch);

    // Returns the view matrix
    glm::mat4 GetViewMatrix() const;

    // Returns the projection matrix
    glm::mat4 GetProjectionMatrix(float aspect, float fov = 45.0f, 
                                  float nearPlane = 0.1f, float farPlane = 100.0f) const;

    // Processes input received from any keyboard-like input system
    void ProcessKeyboard(Camera_Movement direction, float deltaTime);

    // Processes input received from a mouse input system
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

    // Update physics (gravity, jumping, etc.)
    void UpdatePhysics(float deltaTime);

    // Handle jumping
    void Jump();

    // Set ground state
    void SetOnGround(bool onGround, float floorY = 0.0f);

private:
    // Calculates the front vector from Camera's (updated) Euler Angles
    void updateCameraVectors();
};

#endif
