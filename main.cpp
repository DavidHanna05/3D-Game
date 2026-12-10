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

// ---- shared variables from globals.h and scene.h ----
Camera     camera(glm::vec3(0.0f, 1.7f, 10.0f));
float      deltaTime     = 0.0f;
int        currentScene  = 0;
bool       horrorOn      = false;
bool       inInteraction = false;
glm::vec3  playerPos     = glm::vec3(0.0f, 0.0f, 10.0f);
float      playerYaw     = 0.0f;
float      lookPitch     = 0.0f;
CameraMode camMode       = CAM_FIRST_PERSON;
Scene      scenes[2];

int scrWidth  = 1280;
int scrHeight = 720;

// updates viewport when the window is resized
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    scrWidth  = width;
    scrHeight = height > 0 ? height : 1;
    glViewport(0, 0, scrWidth, scrHeight);
}

// forwards left mouse clicks to M2's on-screen view buttons
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        handleButtonClick(xpos, ypos, scrWidth, scrHeight);
    }
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(scrWidth, scrHeight, "Graveyard 3D World", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader modelShader("M3/shaders/model.vert", "M3/shaders/model.frag");

    addObjectsM1(scenes[0]);
    addObjectsM2(scenes[0]);
    addObjectsM3(scenes[1]);
    addObjectsM4(scenes[1]);

    playerPos = scenes[0].spawnPos;
    initButtons();
    initAudio();                     // bonus: opens all sounds and starts the background music

    float lastFrame = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        handleSceneSwitch(window);
        handleAudioKey(window);
        handleHorrorKey(window);
        updateHorror();
        handleCameraKeys(window);
        handleLightKeys(window);
        handleInteraction(window);
        if (!inInteraction) updatePlayer(window);
        else                setFootsteps(false);      // player is frozen during an interaction
        updateInteraction();
        syncGateDoors();      // both gate doors open together
        updateCamera();

        glClearColor(0.02f, 0.02f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        modelShader.use();
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)scrWidth / (float)scrHeight, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);
        modelShader.setVec3("viewPos", camera.Position);

        applyLights(modelShader);
        drawScene(modelShader);
        drawPlayer(modelShader);
        drawButtons();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    closeAudio();
    glfwTerminate();
    return 0;
}
