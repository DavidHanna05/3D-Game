#pragma once
// Lighting (M3): light setup per scene, light animations (L, K), horror light effects
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "globals.h"
#include "shader.h"

// L toggles the light animation, K toggles the flashlight
void handleLightKeys(GLFWwindow* window)
{
    // TODO M3
}

// sets viewPos and every light uniform (moon, 4 point lights, flashlight) for currentScene
void applyLights(Shader& shader)
{
    // TODO M3
}
