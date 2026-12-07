#pragma once
// Interaction system (M4): nearest object, range + angle check, E key, animation, reset
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>
#include <iostream>

#include "globals.h"
#include "scene.h"
#include "camera_control.h"

// ---- interaction state (shared by handleInteraction and updateInteraction) ----
enum InteractState { INTER_IDLE, INTER_FLY_TO, INTER_ANIMATE, INTER_HOLD, INTER_RETURN };
static InteractState interState = INTER_IDLE; // which step of the interaction we are in
static int   interIndex = -1;                 // index of the object in scenes[currentScene].objects
static float interTimer = 0.0f;               // seconds spent in the current step

// returns the index of the nearest interactive object the player is close to AND facing, or -1
static int findInteractTarget()
{
    Scene& s = scenes[currentScene];

    // the direction the player faces (same convention as M1's player.h)
    float yawRad = glm::radians(playerYaw);
    glm::vec3 facing(sin(yawRad), 0.0f, -cos(yawRad));

    int best = -1;
    float bestDist = 1e9f;
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& o = s.objects[i];
        if (!o.interactive) continue;                    // static objects are skipped

        glm::vec3 toObj = o.position - playerPos;        // vector from the player to the object
        toObj.y = 0.0f;                                  // ignore height, compare on the ground only
        float dist = glm::length(toObj);
        if (dist > o.range) continue;                    // check 1: close enough?

        if (dist > 0.001f)
        {
            // check 2: facing it? (same idea as the spotlight cone in the Lighting lab)
            glm::vec3 objDir = glm::normalize(toObj);                   // direction player -> object
            float cosTheta = glm::dot(facing, objDir);                   // cos of the angle between them
            float cutOff = glm::cos(glm::radians(o.maxAngle));           // cos of the allowed angle
            if (cosTheta < cutOff) continue;                             // outside the cone: skip
        }

        if (dist < bestDist) { bestDist = dist; best = i; } // keep the nearest valid one
    }
    return best;
}

// on E: finds the nearest interactive object in range and angle and starts the interaction
void handleInteraction(GLFWwindow* window)
{
    // E counts once per press, not every frame while it is held
    static bool eWasDown = false;
    bool eDown = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
    bool pressed = eDown && !eWasDown;
    eWasDown = eDown;

    if (!pressed || interState != INTER_IDLE) return;  // no new press, or one is already running

    int i = findInteractTarget();
    if (i < 0) return;                                 // nothing in range and angle: do nothing

    SceneObject& o = scenes[currentScene].objects[i];
    interIndex = i;
    interTimer = 0.0f;
    interState = INTER_FLY_TO;                         // step 1: camera flies to the object
    inInteraction = true;                              // blocks WASD and view keys meanwhile
    startCameraFlyTo(o.viewCamPos, o.viewCamTarget);   // M2's camera function
    std::cout << "Interact: " << o.name << std::endl;  // temporary, for testing
}

// runs the interaction state machine: fly-to, animate, hold, return + reset
void updateInteraction()
{
    // TODO M4
}
