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
static int   interScene = 0;                  // the scene the interaction started in

const float ANIM_TIME = 2.0f;                 // seconds the object animates
const float HOLD_TIME = 1.0f;                 // seconds it stays in its final state
const float RETURN_TIME = 1.0f;               // seconds it animates back (same as M2's camera fly)
const float SPIN_SPEED = 180.0f;              // degrees per second for ANIM_SPIN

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
    interScene = currentScene;
    interTimer = 0.0f;
    horrorPausedIndex = i;                             // horror mode leaves this object alone meanwhile
    resetObject(o);                                    // start the interaction from the initial state
    interState = INTER_FLY_TO;                         // step 1: camera flies to the object
    inInteraction = true;                              // blocks WASD and view keys meanwhile
    startCameraFlyTo(o.viewCamPos, o.viewCamTarget);   // M2's camera function
    std::cout << "Interact: " << o.name << std::endl;  // temporary, for testing
}

// applies the object's animation at progress t (0 = initial state, 1 = final state)
static void applyAnimation(SceneObject& o, float t)
{
    if (o.animType == ANIM_TRANSLATE) o.animOffset   = o.animTarget * t;                         // slide
    if (o.animType == ANIM_ROTATE)    o.animRotation = o.animTarget * t;                         // turn
    if (o.animType == ANIM_SCALE)     o.animScale    = glm::mix(1.0f, o.animTargetScale, t);     // grow / shrink
    if (o.animType == ANIM_COLOR)     o.tint         = glm::mix(glm::vec3(1.0f), o.animTarget, t); // recolor
    if (o.animGlow != glm::vec3(1.0f)) o.tint        = glm::mix(glm::vec3(1.0f), o.animGlow, t);   // extra glow on top of the motion
    // ANIM_SPIN is continuous, so it is handled in updateInteraction with deltaTime
}

// runs the interaction state machine: fly-to, animate, hold, return + reset
void updateInteraction()
{
    if (interState == INTER_IDLE) return;                // nothing running

    // the player switched scenes mid-interaction: stop it and reset the object
    if (interScene != currentScene)
    {
        resetObject(scenes[interScene].objects[interIndex]);
        startCameraReturn();
        interState = INTER_IDLE;
        interIndex = -1;
        horrorPausedIndex = -1;
        inInteraction = false;
        return;
    }

    SceneObject& o = scenes[interScene].objects[interIndex];
    interTimer += deltaTime;                             // time-based

    if (interState == INTER_FLY_TO)                      // step 1: wait for M2's camera to arrive
    {
        if (cameraFlyDone()) { interState = INTER_ANIMATE; interTimer = 0.0f; }
    }
    else if (interState == INTER_ANIMATE)                // step 2: animate from 0 to 1 over ANIM_TIME
    {
        float t = glm::min(interTimer / ANIM_TIME, 1.0f);
        if (o.animType == ANIM_SPIN) o.animRotation += o.animTarget * SPIN_SPEED * deltaTime;
        else                         applyAnimation(o, t);
        if (interTimer >= ANIM_TIME) { interState = INTER_HOLD; interTimer = 0.0f; }
    }
    else if (interState == INTER_HOLD)                   // step 3: short pause in the final state
    {
        if (o.animType == ANIM_SPIN) o.animRotation += o.animTarget * SPIN_SPEED * deltaTime;
        if (interTimer >= HOLD_TIME)
        {
            startCameraReturn();                         // M2's camera flies back to normal
            interState = INTER_RETURN;
            interTimer = 0.0f;
        }
    }
    else if (interState == INTER_RETURN)                 // step 4: animate back while the camera returns
    {
        float t = 1.0f - glm::min(interTimer / RETURN_TIME, 1.0f);   // goes from 1 back to 0
        if (o.animType != ANIM_SPIN) applyAnimation(o, t);
        if (interTimer >= RETURN_TIME && cameraFlyDone())
        {
            resetObject(o);                              // exact initial state (also stops a spin)
            interState = INTER_IDLE;
            interIndex = -1;
            horrorPausedIndex = -1;                      // horror mode may move it again
            inInteraction = false;                       // the player can walk again
        }
    }
}
