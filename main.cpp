// main.cpp (M1): window, GLAD, callbacks, deltaTime, render loop. Calls everyone's functions.
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "camera.h"
#include "shader.h"
#include "model.h"

#include "globals.h"
#include "scene.h"
#include "audio.h"
#include "player.h"
#include "horror.h"
#include "camera_control.h"
#include "ui_buttons.h"
#include "lights.h"
#include "interaction.h"
#include "objects_m1.h"
#include "objects_m2.h"
#include "objects_m3.h"
#include "objects_m4.h"

// TODO M1: define the shared variables from globals.h and Scene scenes[2]

int main() {
    // TODO M1: window, GLAD, load both scenes (addObjectsM1..M4), render loop in the Section 5 order:
    // deltaTime = ...;
    // handleSceneSwitch(window);
    // handleHorrorKey(window); updateHorror();
    // handleCameraKeys(window);
    // handleLightKeys(window);
    // handleInteraction(window);
    // if (!inInteraction) updatePlayer(window);
    // updateInteraction();
    // updateCamera();
    // modelShader.use(); set view + projection; set "viewPos";
    // applyLights(modelShader);
    // drawScene(modelShader);
    // drawPlayer(modelShader);
    // drawButtons();
    return 0;
}
