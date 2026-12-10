#pragma once
// Player movement (WASD + boundaries), player model drawing and scene switching (M1)
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "globals.h"
#include "scene.h"
#include "audio.h"

inline Model* playerModel = nullptr;

// WASD moves playerPos along playerYaw (time-based) and keeps it inside the scene boundaries
inline void updatePlayer(GLFWwindow* window)
{
    float speed = 5.0f * deltaTime;
    float yawRad = glm::radians(playerYaw);
    glm::vec3 forward(sin(yawRad), 0.0f, -cos(yawRad));
    glm::vec3 right(cos(yawRad), 0.0f, sin(yawRad));

    glm::vec3 move(0.0f);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) move += forward;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) move -= forward;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) move += right;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) move -= right;

    bool walking = glm::length(move) > 0.001f;
    if (walking)
    {
        playerPos += glm::normalize(move) * speed;
    }
    setFootsteps(walking);                                  // bonus: footsteps while moving

    Scene& s = scenes[currentScene];
    bool hitBoundary = false;
    if (playerPos.x < s.minXZ.x) { playerPos.x = s.minXZ.x; hitBoundary = true; }
    if (playerPos.x > s.maxXZ.x) { playerPos.x = s.maxXZ.x; hitBoundary = true; }
    if (playerPos.z < s.minXZ.y) { playerPos.z = s.minXZ.y; hitBoundary = true; }
    if (playerPos.z > s.maxXZ.y) { playerPos.z = s.maxXZ.y; hitBoundary = true; }

    static float boundaryCooldown = 0.0f;
    if (boundaryCooldown > 0.0f) boundaryCooldown -= deltaTime;
    if (hitBoundary && boundaryCooldown <= 0.0f)
    {
        playSound("sounds/boundary.wav");
        boundaryCooldown = 0.5f;
    }
}

// draws the gravekeeper at playerPos rotated by playerYaw (hidden in first person)
inline void drawPlayer(Shader& shader)
{
    if (camMode == CAM_FIRST_PERSON || playerModel == nullptr) return;

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, playerPos + glm::vec3(0.0f, 0.29f, 0.0f));
    // The gravekeeper asset faces the opposite direction from the game forward vector.
    // Add 180 degrees so third-person views show the character's back from behind.
    model = glm::rotate(model, glm::radians(180.0f - playerYaw), glm::vec3(0.0f, 1.0f, 0.0f));
    // The textured gravekeeper OBJ is about 0.6 units tall before scaling.
    // Scale it to roughly human height so it remains visible in third-person and fixed views.
    model = glm::scale(model, glm::vec3(2.2f));
    shader.setMat4("model", model);
    shader.setVec3("tint", glm::vec3(1.0f));
    playerModel->Draw(shader);
}

// Z = Cemetery Grounds, X = Chapel Ruins, any time
inline void handleSceneSwitch(GLFWwindow* window)
{
    static bool zWasPressed = false;
    static bool xWasPressed = false;
    bool zPressed = glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS;
    bool xPressed = glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS;

    int target = -1;
    if (zPressed && !zWasPressed) target = 0;
    if (xPressed && !xWasPressed) target = 1;

    zWasPressed = zPressed;
    xWasPressed = xPressed;

    if (target != -1 && target != currentScene)
    {
        currentScene = target;
        playSfx("scene");                                   // bonus: scene switch sound
        playerPos = scenes[currentScene].spawnPos;
        playerYaw = 0.0f;
        lookPitch = 0.0f;
        inInteraction = false;
        for (SceneObject& o : scenes[currentScene].objects)
            resetObject(o);
    }
}
