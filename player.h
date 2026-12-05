#pragma once
// Player movement (WASD + boundaries), player model drawing and scene switching (M1)
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "globals.h"
#include "scene.h"

// WASD moves playerPos along playerYaw (time-based) and keeps it inside the scene boundaries
void updatePlayer(GLFWwindow* window)
{
    // TODO M1
}

// draws the gravekeeper at playerPos rotated by playerYaw (hidden in first person)
void drawPlayer(Shader& shader)
{
    // TODO M1
}

// Z = Cemetery Grounds, X = Chapel Ruins, any time
void handleSceneSwitch(GLFWwindow* window)
{
    // TODO M1
}
