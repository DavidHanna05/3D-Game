#pragma once
// Lighting (M3): moon (directional), 4 point lights, flashlight (spotlight)
// Same lights as Lab 5 6_multiple_lights.cpp, but placed for our two scenes
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>
#include <cstdlib>

#include "globals.h"
#include "shader.h"
#include "audio.h"

// ---- where the lights are ----
// point light 0: inside the lantern (Scene A) and on the candle stand (Scene B)
const glm::vec3 lanternPos     = glm::vec3(-0.4f, 0.0f, 1.2f);    // same as lantern.position in objects_m2.h
const glm::vec3 candleStandPos = glm::vec3(2.5f, 0.0f, -6.0f);    // M3 puts the candle stand here

// point lights 1-3: the will-o-wisps float in small circles around these points
// (kept in open space, away from the models, so they do not wash them in one color)
const glm::vec3 wispCenters[3] = {
    glm::vec3( 6.0f, 2.5f,  2.0f),
    glm::vec3(-2.0f, 2.5f,  2.0f),
    glm::vec3(-4.0f, 2.5f, -7.0f)
};
const float wispStrength = 0.5f;    // wisps are soft glows, weaker than the candle

// ---- light switches ----
inline bool lightAnimOn  = false;   // L key: wisps change color, moon fades in and out
inline bool flashlightOn = true;    // K key: flashlight on / off
inline float horrorFade  = 0.0f;    // 0 = normal lights, 1 = full horror lights (changes slowly)

// moves horrorFade toward 1 when horror is on and back toward 0 when it is off (takes 2 seconds)
inline void updateHorrorFade()
{
    if (horrorOn) horrorFade = horrorFade + deltaTime * 0.5f;
    else          horrorFade = horrorFade - deltaTime * 0.5f;
    horrorFade = glm::clamp(horrorFade, 0.0f, 1.0f);
}

// L toggles the light animation, K toggles the flashlight (once per press)
inline void handleLightKeys(GLFWwindow* window)
{
    static bool lWasPressed = false;
    static bool kWasPressed = false;

    bool lPressed = glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS;
    if (lPressed && !lWasPressed)
    {
        lightAnimOn = !lightAnimOn;
        playSound("sounds/light.wav");
    }
    lWasPressed = lPressed;

    bool kPressed = glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS;
    if (kPressed && !kWasPressed)
    {
        flashlightOn = !flashlightOn;
        playSound("sounds/light.wav");
    }
    kWasPressed = kPressed;
}

// sets all uniforms of point light number i (same values as the lab)
inline void setPointLight(Shader& shader, int i, glm::vec3 position, glm::vec3 color)
{
    std::string name = "pointLights[" + std::to_string(i) + "]";
    shader.setVec3(name + ".position", position);
    shader.setVec3(name + ".ambient", color * 0.05f);
    shader.setVec3(name + ".diffuse", color);
    shader.setVec3(name + ".specular", color);
    shader.setFloat(name + ".constant", 1.0f);
    shader.setFloat(name + ".linear", 0.09f);
    shader.setFloat(name + ".quadratic", 0.032f);
}

// sends every light of the current scene to the shader (called once per frame)
inline void applyLights(Shader& shader)
{
    float time = (float)glfwGetTime();
    updateHorrorFade();

    shader.setVec3("viewPos", camera.Position);
    shader.setFloat("material.shininess", 32.0f);

    // ---------- 1. directional light: the moon ----------
    glm::vec3 moonColor = glm::vec3(0.4f, 0.45f, 0.6f);         // cold blue-white
    if (currentScene == 1) moonColor = moonColor * 0.8f;        // a bit weaker inside the chapel ruins
    if (lightAnimOn) moonColor = moonColor * (0.5f + 0.5f * sin(time));   // L: fades in and out
    moonColor = moonColor * glm::mix(1.0f, 0.1f, horrorFade);              // horror: dims to almost dark

    shader.setVec3("dirLight.direction", -0.2f, -1.0f, -0.3f);
    shader.setVec3("dirLight.ambient", moonColor * 0.35f);       // enough to read the textures in the dark
    shader.setVec3("dirLight.diffuse", moonColor);
    shader.setVec3("dirLight.specular", moonColor * 0.5f);

    // ---------- 2. point light 0: lantern or candle flame ----------
    glm::vec3 flamePos = lanternPos;
    flamePos.y = flamePos.y + 0.6f;                             // just above the lantern (model is about 0.4 tall)
    if (currentScene == 1)
    {
        flamePos = candleStandPos;
        flamePos.y = flamePos.y + 1.5f;                         // at the candle flames (stand is about 1.6 tall)
    }
    glm::vec3 flameColor = glm::vec3(1.0f, 0.7f, 0.3f);         // warm orange
    if (horrorOn) flameColor = flameColor * (rand() % 100 / 100.0f);   // horror: flame flickers
    setPointLight(shader, 0, flamePos, flameColor);

    // ---------- 3. point lights 1-3: the wisps ----------
    for (int i = 0; i < 3; i++)
    {
        // move in a circle of radius 1.5 around its center
        glm::vec3 wispPos = wispCenters[i] + glm::vec3(cos(time + i) * 1.5f, 0.0f, sin(time + i) * 1.5f);

        glm::vec3 wispColor = glm::vec3(0.3f, 0.8f, 0.9f);     // ghostly blue-green
        if (lightAnimOn)                                         // L: color changes over time
            wispColor = glm::vec3(sin(time + i), cos(time + i), 1.0f) * 0.5f + 0.5f;

        // horror: wisps slowly turn red and creep toward the player's head, then back a bit
        glm::vec3 playerHead = playerPos + glm::vec3(0.0f, 1.5f, 0.0f);
        float creep = 0.5f + 0.3f * sin(time * 0.7f + i);       // between 0.2 and 0.8
        wispColor = glm::mix(wispColor, glm::vec3(1.0f, 0.0f, 0.0f), horrorFade);
        wispPos   = glm::mix(wispPos, playerHead, creep * horrorFade);

        setPointLight(shader, i + 1, wispPos, wispColor * wispStrength);
    }

    // ---------- 4. spotlight: the flashlight on the camera ----------
    bool flashlightVisible = flashlightOn;
    if (horrorOn && rand() % 100 < 15) flashlightVisible = false;   // horror: random flicker

    shader.setBool("flashlightOn", flashlightVisible);
    shader.setVec3("spotLight.position", camera.Position);
    shader.setVec3("spotLight.direction", camera.Front);
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", 1.0f, 1.0f, 0.9f);
    shader.setVec3("spotLight.specular", 1.0f, 1.0f, 1.0f);
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(17.5f)));
}
