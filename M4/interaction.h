#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>
#include <iostream>

#include "globals.h"
#include "scene.h"
#include "camera_control.h"

enum InteractState { INTER_IDLE, INTER_FLY_TO, INTER_ANIMATE, INTER_HOLD, INTER_RETURN };
static InteractState interState = INTER_IDLE;
static int   interIndex = -1;
static float interTimer = 0.0f;
static int   interScene = 0;

const float ANIM_TIME = 2.0f;
const float HOLD_TIME = 1.0f;
const float RETURN_TIME = 1.0f;
const float SPIN_SPEED = 180.0f;

static int findInteractTarget()
{
    Scene& s = scenes[currentScene];

    float yawRad = glm::radians(playerYaw);
    glm::vec3 facing(sin(yawRad), 0.0f, -cos(yawRad));

    int best = -1;
    float bestDist = 1e9f;
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& o = s.objects[i];
        if (!o.interactive) continue;

        glm::vec3 toObj = o.position - playerPos;
        toObj.y = 0.0f;
        float dist = glm::length(toObj);
        if (dist > o.range) continue;

        if (dist > 0.001f)
        {

            glm::vec3 objDir = glm::normalize(toObj);
            float cosTheta = glm::dot(facing, objDir);
            float cutOff = glm::cos(glm::radians(o.maxAngle));
            if (cosTheta < cutOff) continue;
        }

        if (dist < bestDist) { bestDist = dist; best = i; }
    }
    return best;
}

void handleInteraction(GLFWwindow* window)
{

    static bool eWasDown = false;
    bool eDown = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
    bool pressed = eDown && !eWasDown;
    eWasDown = eDown;

    if (!pressed || interState != INTER_IDLE) return;

    int i = findInteractTarget();
    if (i < 0) return;

    SceneObject& o = scenes[currentScene].objects[i];
    interIndex = i;
    interScene = currentScene;
    interTimer = 0.0f;
    horrorPausedIndex = i;
    resetObject(o);
    interState = INTER_FLY_TO;
    inInteraction = true;
    startCameraFlyTo(o.viewCamPos, o.viewCamTarget);
    std::cout << "Interact: " << o.name << std::endl;
}

static void applyAnimation(SceneObject& o, float t)
{
    if (o.animType == ANIM_TRANSLATE) o.animOffset   = o.animTarget * t;
    if (o.animType == ANIM_ROTATE)    o.animRotation = o.animTarget * t;
    if (o.animType == ANIM_SCALE)     o.animScale    = glm::mix(1.0f, o.animTargetScale, t);
    if (o.animType == ANIM_COLOR)     o.tint         = glm::mix(glm::vec3(1.0f), o.animTarget, t);
    if (o.animGlow != glm::vec3(1.0f)) o.tint        = glm::mix(glm::vec3(1.0f), o.animGlow, t);

}

void updateInteraction()
{
    if (interState == INTER_IDLE) return;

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
    interTimer += deltaTime;

    if (interState == INTER_FLY_TO)
    {
        if (cameraFlyDone()) { interState = INTER_ANIMATE; interTimer = 0.0f; }
    }
    else if (interState == INTER_ANIMATE)
    {
        float t = glm::min(interTimer / ANIM_TIME, 1.0f);
        if (o.animType == ANIM_SPIN) o.animRotation += o.animTarget * SPIN_SPEED * deltaTime;
        else                         applyAnimation(o, t);
        if (interTimer >= ANIM_TIME) { interState = INTER_HOLD; interTimer = 0.0f; }
    }
    else if (interState == INTER_HOLD)
    {
        if (o.animType == ANIM_SPIN) o.animRotation += o.animTarget * SPIN_SPEED * deltaTime;
        if (interTimer >= HOLD_TIME)
        {
            startCameraReturn();
            interState = INTER_RETURN;
            interTimer = 0.0f;
        }
    }
    else if (interState == INTER_RETURN)
    {
        float t = 1.0f - glm::min(interTimer / RETURN_TIME, 1.0f);
        if (o.animType != ANIM_SPIN) applyAnimation(o, t);
        if (interTimer >= RETURN_TIME && cameraFlyDone())
        {
            resetObject(o);
            interState = INTER_IDLE;
            interIndex = -1;
            horrorPausedIndex = -1;
            inInteraction = false;
        }
    }
}
