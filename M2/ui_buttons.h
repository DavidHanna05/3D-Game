#pragma once
// 4 on-screen buttons: Top, Front, Side, Perspective (M2)
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "globals.h"
#include "shader.h"

// loads shaders/ui.vert + ui.frag, the quad and the 4 textures from textures/ui/
void initButtons()
{
    // TODO M2
}

// draws the 4 buttons (orthographic projection, depth test off), active one highlighted
void drawButtons()
{
    // TODO M2
}

// mouse click at window position (x, y): same as keys 1-4 when inside a button
void handleButtonClick(double x, double y, int w, int h)
{
    // TODO M2
}
