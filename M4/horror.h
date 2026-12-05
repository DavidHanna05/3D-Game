#pragma once
// Horror effect (M4): H toggle, camera shake offset, objects moving on their own
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "globals.h"
#include "scene.h"

// H toggles horrorOn at any time in any scene
void handleHorrorKey(GLFWwindow* window)
{
    // TODO M4
}

// animates every object with a horrorType while horrorOn (resets them when it turns off)
void updateHorror()
{
    // TODO M4
}

// small camera shake offset while horrorOn (added by M2 to the camera position)
glm::vec3 horrorShakeOffset()
{
    return glm::vec3(0.0f); // TODO M4
}
