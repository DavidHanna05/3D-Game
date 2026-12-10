#pragma once
// Horror effect (M4): H toggle, camera shake offset, objects moving on their own
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>

#include "globals.h"
#include "scene.h"
#include "audio.h"

// index of the object being interacted with (set by interaction.h), so horror does not move it; -1 = none
static int horrorPausedIndex = -1;

const float SHAKE_AMOUNT = 0.05f;   // how far the camera shakes (units)

// H toggles horrorOn at any time in any scene
void handleHorrorKey(GLFWwindow* window)
{
    // H counts once per press, not every frame while it is held
    static bool hWasDown = false;
    bool hDown = glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS;
    bool pressed = hDown && !hWasDown;
    hWasDown = hDown;
    if (!pressed) return;

    horrorOn = !horrorOn;                                     // switch on <-> off
    if (horrorOn) playSfx("scream");                          // bonus: scream when horror starts

    if (!horrorOn)                                            // turned off: put objects back to normal
    {
        Scene& s = scenes[currentScene];
        for (int i = 0; i < (int)s.objects.size(); i++)
        {
            if (i == horrorPausedIndex) continue;             // the interaction resets this one itself
            if (s.objects[i].horrorType != ANIM_NONE) resetObject(s.objects[i]);
        }
    }
}

// animates every object with a horrorType while horrorOn (resets them when it turns off)
void updateHorror()
{
    if (!horrorOn) return;

    float time = (float)glfwGetTime();
    Scene& s = scenes[currentScene];
    for (int i = 0; i < (int)s.objects.size(); i++)
    {
        SceneObject& o = s.objects[i];
        if (o.horrorType == ANIM_NONE) continue;              // this object has no horror animation
        if (i == horrorPausedIndex) continue;                 // being interacted with right now

        float phase = i * 1.7f;                               // so objects do not all move in sync

        // horrorTarget = the biggest offset / angle / size change / color, like animTarget
        if (o.horrorType == ANIM_TRANSLATE)                   // rattles back and forth (coffin, lid)
            o.animOffset = o.horrorTarget * sin(time * 6.0f + phase);
        if (o.horrorType == ANIM_ROTATE)                      // slowly swings / creaks (gate, bell, scarecrow)
            o.animRotation = o.horrorTarget * sin(time * 1.2f + phase);
        if (o.horrorType == ANIM_SPIN)                        // keeps turning slowly
            o.animRotation += o.horrorTarget * deltaTime;
        if (o.horrorType == ANIM_SCALE)                       // flickers in size (candle)
            o.animScale = 1.0f + o.horrorTarget.x * sin(time * 6.0f + phase);
        if (o.horrorType == ANIM_COLOR)                       // color pulses (lantern, bottle)
            o.tint = glm::mix(glm::vec3(1.0f), o.horrorTarget, 0.5f + 0.5f * sin(time * 2.5f + phase));
    }
}

// small camera shake offset while horrorOn (added by M2 to the camera position)
glm::vec3 horrorShakeOffset()
{
    if (!horrorOn) return glm::vec3(0.0f);

    // three fast sines with different speeds give a shaky, uneven movement
    float time = (float)glfwGetTime();
    return glm::vec3(sin(time * 37.0f), sin(time * 53.0f) * 0.7f, sin(time * 29.0f)) * SHAKE_AMOUNT;
}
