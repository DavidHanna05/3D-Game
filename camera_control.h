#pragma once
// Camera system (M2): FP/TP, Top/Front/Side views, arrow keys, fly-to, camera shake hook
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "globals.h"
#include "scene.h"
#include "horror.h"

// arrow keys turn / look (time-based), keys 1-4 switch views
void handleCameraKeys(GLFWwindow* window)
{
    // TODO M2
}

// sets camera.Position / Yaw / Pitch from the current mode (+ horror shake)
void updateCamera()
{
    // TODO M2
}

// smoothly moves the camera to pos looking at target (about 1 second)
void startCameraFlyTo(glm::vec3 pos, glm::vec3 target)
{
    // TODO M2
}

// moves the camera back to the normal navigation mode
void startCameraReturn()
{
    // TODO M2
}

// true when the fly-to / return movement has finished
bool cameraFlyDone()
{
    return true; // TODO M2
}
