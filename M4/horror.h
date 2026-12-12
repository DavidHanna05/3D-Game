#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>

#include "globals.h"
#include "scene.h"
#include "audio.h"

static int horrorPausedIndex = -1;

const float SHAKE_AMOUNT = 0.05f;

void handleHorrorKey(GLFWwindow* window)
{

    static bool hWasDown = false;
    bool hDown = glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS;
    bool pressed = hDown && !hWasDown;
    hWasDown = hDown;
    if (!pressed) return;

    horrorOn = !horrorOn;
    if (horrorOn) playSfx("scream");

    if (!horrorOn)
    {
        Scene& s = scenes[currentScene];
        for (int i = 0; i < (int)s.objects.size(); i++)
        {
            if (i == horrorPausedIndex) continue;
            if (s.objects[i].horrorType != ANIM_NONE) resetObject(s.objects[i]);
        }
    }
}

void updateHorror()
{
    if (!horrorOn) return;

    float time = (float)glfwGetTime();
    Scene& s = scenes[currentScene];
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& o = s.objects[i];
        if (o.horrorType == ANIM_NONE) continue;
        if (i == horrorPausedIndex) continue;

        float phase = i * 1.7f;

        if (o.horrorType == ANIM_TRANSLATE)
            o.animOffset = o.horrorTarget * sin(time * 6.0f + phase);
        if (o.horrorType == ANIM_ROTATE)
            o.animRotation = o.horrorTarget * sin(time * 1.2f + phase);
        if (o.horrorType == ANIM_SPIN)
            o.animRotation += o.horrorTarget * deltaTime;
        if (o.horrorType == ANIM_SCALE)
            o.animScale = 1.0f + o.horrorTarget.x * sin(time * 6.0f + phase);
        if (o.horrorType == ANIM_COLOR)
            o.tint = glm::mix(glm::vec3(1.0f), o.horrorTarget, 0.5f + 0.5f * sin(time * 2.5f + phase));
    }
}

glm::vec3 horrorShakeOffset()
{
    if (!horrorOn) return glm::vec3(0.0f);

    float time = (float)glfwGetTime();
    return glm::vec3(sin(time * 37.0f), sin(time * 53.0f) * 0.7f, sin(time * 29.0f)) * SHAKE_AMOUNT;
}
