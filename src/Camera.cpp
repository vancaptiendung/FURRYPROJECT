#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : Position(position), WorldUp(up), Yaw(yaw), Pitch(pitch),
      MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), MaxPitch(MAX_PITCH),
      Velocity(0.0f), IsOnGround(false), GravityAcceleration(GRAVITY)
{
    updateCameraVectors();
}

Camera::Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch)
    : Position(posX, posY, posZ), WorldUp(upX, upY, upZ), Yaw(yaw), Pitch(pitch),
      MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), MaxPitch(MAX_PITCH),
      Velocity(0.0f), IsOnGround(false), GravityAcceleration(GRAVITY)
{
    updateCameraVectors();
}

glm::mat4 Camera::GetViewMatrix() const
{
    float viewpointDis = 0;
    if (viewpointType == 1){viewpointDis = viewpointFar;}
    if (viewpointType == 2){viewpointDis = -viewpointFar;}
    return glm::lookAt(Position - Front * viewpointDis, Position + Front, Up);
}

glm::mat4 Camera::GetProjectionMatrix(float aspect, float fov, float nearPlane, float farPlane) const
{
    return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
}

void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
    float velocity = MovementSpeed * deltaTime;

    glm::vec3 realFront = glm::normalize(glm::vec3(Front.x, 0.0f, Front.z));
    
    if (direction == FORWARD)
        Position += realFront * velocity;
    if (direction == BACKWARD)
        Position -= realFront * velocity;
    if (direction == LEFT)
        Position -= Right * velocity;
    if (direction == RIGHT)
        Position += Right * velocity;
    if (direction == UP)
        Position += WorldUp * velocity;
    if (direction == DOWN)
        Position -= WorldUp * velocity;
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch)
{
    // std::cout<< xoffset <<", "<< yoffset <<std::endl;
    xoffset *= MouseSensitivity;
    yoffset *= MouseSensitivity;

    Yaw += xoffset;
    Pitch += yoffset;

    // Make sure that when pitch is out of bounds, screen doesn't get flipped
    if (constrainPitch)
    {
        if (Pitch > MaxPitch)
            Pitch = MaxPitch;
        if (Pitch < -MaxPitch)
            Pitch = -MaxPitch;
    }

    // Update Front, Right and Up Vectors using the updated Euler angles
    updateCameraVectors();
}

void Camera::UpdatePhysics(float deltaTime)
{
    // Apply gravity
    if (!IsOnGround)
    {
        Velocity.y += GravityAcceleration * deltaTime;
    }
    else
    {
        // Clamp velocity when on ground
        if (Velocity.y < 0.0f)
            Velocity.y = 0.0f;
    }

    // Apply velocity to position
    Position += Velocity * deltaTime;

    // Floor collision (simple ground plane at y = 0)
    if (Position.y <= 0.0f)
    {
        Position.y = 0.0f;
        IsOnGround = true;
        Velocity.y = 0.0f;
    }
}

void Camera::Jump()
{
    if (IsOnGround)
    {
        Velocity.y = JUMP_FORCE;
        IsOnGround = false;
    }
}

void Camera::SetOnGround(bool onGround, float floorY)
{
    IsOnGround = onGround;
    if (onGround && Position.y <= floorY)
    {
        Position.y = floorY;
        Velocity.y = 0.0f;
    }
}

void Camera::updateCameraVectors()
{
    // Calculate the new Front vector
    glm::vec3 front;
    front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    front.y = sin(glm::radians(Pitch));
    front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    Front = glm::normalize(front);

    // Also re-calculate the Right and Up vector
    Right = glm::normalize(glm::cross(Front, WorldUp));  // Normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    Up = glm::normalize(glm::cross(Right, Front));
}
