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
const glm::vec3 wispCircleCenters[3] = {
    glm::vec3( 6.0f, 2.5f,  2.0f),
    glm::vec3(-2.0f, 2.5f,  2.0f),
    glm::vec3(-4.0f, 2.5f, -7.0f)
};
const float wispCircleRadius = 1.5f;

// ---- light switches ----
inline bool lightColorAnimationOn = false;   // L key: wisps change color, moon fades in and out
inline bool flashlightOn          = true;    // K key: flashlight on / off

// L toggles the light color animation, K toggles the flashlight (once per press, not every frame)
inline void handleLightKeys(GLFWwindow* window)
{
    static bool lKeyWasDown = false;
    static bool kKeyWasDown = false;

    bool lKeyIsDown = glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS;
    if (lKeyIsDown && !lKeyWasDown)
    {
        lightColorAnimationOn = !lightColorAnimationOn;
        playSound("sounds/light.wav");
    }
    lKeyWasDown = lKeyIsDown;

    bool kKeyIsDown = glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS;
    if (kKeyIsDown && !kKeyWasDown)
    {
        flashlightOn = !flashlightOn;
        playSound("sounds/light.wav");
    }
    kKeyWasDown = kKeyIsDown;
}

// sets all uniforms of point light number lightIndex (same values as the lab)
inline void setPointLight(Shader& shader, int lightIndex, glm::vec3 position, glm::vec3 color)
{
    std::string uniformName = "pointLights[" + std::to_string(lightIndex) + "]";
    shader.setVec3(uniformName + ".position", position);
    shader.setVec3(uniformName + ".ambient", color * 0.05f);
    shader.setVec3(uniformName + ".diffuse", color);
    shader.setVec3(uniformName + ".specular", color);
    shader.setFloat(uniformName + ".constant", 1.0f);
    shader.setFloat(uniformName + ".linear", 0.09f);
    shader.setFloat(uniformName + ".quadratic", 0.032f);
}

// sends every light of the current scene to the shader (called once per frame)
inline void applyLights(Shader& shader)
{
    float secondsSinceStart = (float)glfwGetTime();
    shader.setFloat("material.shininess", 32.0f);

    // ---------- 1. directional light: the moon ----------
    glm::vec3 moonColor = glm::vec3(0.4f, 0.45f, 0.6f);                 // cold blue-white
    if (currentScene == 1) moonColor = moonColor * 0.8f;                // a bit weaker inside the chapel ruins
    if (lightColorAnimationOn)                                          // L: fades in and out
        moonColor = moonColor * (0.5f + 0.5f * sin(secondsSinceStart));
    if (horrorOn) moonColor = moonColor * 0.1f;                         // horror: almost dark

    shader.setVec3("dirLight.direction", -0.2f, -1.0f, -0.3f);
    shader.setVec3("dirLight.ambient", moonColor * 0.35f);              // enough to read the textures in the dark
    shader.setVec3("dirLight.diffuse", moonColor);
    shader.setVec3("dirLight.specular", moonColor * 0.5f);

    // ---------- 2. point light 0: lantern or candle flame ----------
    glm::vec3 flameLightPosition = lanternPos + glm::vec3(0.0f, 0.6f, 0.0f);          // just above the lantern (about 0.4 tall)
    if (currentScene == 1)
        flameLightPosition = candleStandPos + glm::vec3(0.0f, 1.5f, 0.0f);            // at the candle flames (stand about 1.6 tall)

    glm::vec3 flameLightColor = glm::vec3(1.0f, 0.7f, 0.3f);                          // warm orange
    if (horrorOn) flameLightColor = flameLightColor * (rand() % 100 / 100.0f);        // horror: random brightness = flicker
    setPointLight(shader, 0, flameLightPosition, flameLightColor);

    // ---------- 3. point lights 1-3: the wisps ----------
    for (int wispIndex = 0; wispIndex < 3; wispIndex++)
    {
        float wispAngle = secondsSinceStart + wispIndex;                // each wisp is one step ahead of the previous one

        // moves in a circle around its center: cos for x, sin for z
        glm::vec3 wispPosition = wispCircleCenters[wispIndex]
            + glm::vec3(cos(wispAngle) * wispCircleRadius, 0.0f, sin(wispAngle) * wispCircleRadius);

        glm::vec3 wispColor = glm::vec3(0.3f, 0.8f, 0.9f);              // ghostly blue-green
        if (lightColorAnimationOn)                                      // L: color changes over time (each channel 0..1)
            wispColor = glm::vec3(sin(wispAngle), cos(wispAngle), 1.0f) * 0.5f + 0.5f;
        if (horrorOn)
            wispColor = glm::vec3(1.0f, 0.0f, 0.0f);                    // horror: blood red

        setPointLight(shader, wispIndex + 1, wispPosition, wispColor * 0.5f);   // * 0.5: wisps are softer than the flame
    }

    // ---------- 4. spotlight: the flashlight on the camera ----------
    bool flashlightShining = flashlightOn;
    if (horrorOn && rand() % 100 < 15) flashlightShining = false;       // horror: off in 15% of frames = flicker

    shader.setBool("flashlightOn", flashlightShining);
    shader.setVec3("spotLight.position", camera.Position);
    shader.setVec3("spotLight.direction", camera.Front);
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", 1.0f, 1.0f, 0.9f);
    shader.setVec3("spotLight.specular", 1.0f, 1.0f, 1.0f);
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(12.5f)));       // full brightness inside 12.5 degrees
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(17.5f)));  // fades out to 17.5 degrees
}
