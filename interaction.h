#pragma once
// Interaction system (M4): nearest object, range + angle check, E key, animation, reset
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "globals.h"
#include "scene.h"
#include "camera_control.h"

// on E: finds the nearest interactive object in range and angle and starts the interaction
void handleInteraction(GLFWwindow* window)
{
    // TODO M4
}

// runs the interaction state machine: fly-to, animate, hold, return + reset
void updateInteraction()
{
    // TODO M4
}
