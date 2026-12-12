#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>
#include <cstdlib>

#include "globals.h"
#include "shader.h"
#include "audio.h"

const glm::vec3 lanternPos     = glm::vec3(-0.4f, 0.0f, 1.2f);
const glm::vec3 candleStandPos = glm::vec3(2.5f, 0.0f, -6.0f);

const glm::vec3 wispCircleCenters[3] = {
    glm::vec3( 6.0f, 2.5f,  2.0f),
    glm::vec3(-2.0f, 2.5f,  2.0f),
    glm::vec3(-4.0f, 2.5f, -7.0f)
};
const float wispCircleRadius = 1.5f;

inline bool lightColorAnimationOn = false;
inline bool flashlightOn          = true;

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

inline void applyLights(Shader& shader)
{
    float secondsSinceStart = (float)glfwGetTime();
    shader.setFloat("material.shininess", 32.0f);

    glm::vec3 moonColor = glm::vec3(0.4f, 0.45f, 0.6f);
    if (currentScene == 1) moonColor = moonColor * 0.8f;
    if (lightColorAnimationOn)
        moonColor = moonColor * (0.5f + 0.5f * sin(secondsSinceStart));
    if (horrorOn) moonColor = moonColor * 0.1f;

    shader.setVec3("dirLight.direction", -0.2f, -1.0f, -0.3f);
    shader.setVec3("dirLight.ambient", moonColor * 0.35f);
    shader.setVec3("dirLight.diffuse", moonColor);
    shader.setVec3("dirLight.specular", moonColor * 0.5f);

    glm::vec3 flameLightPosition = lanternPos + glm::vec3(0.0f, 0.6f, 0.0f);
    if (currentScene == 1)
        flameLightPosition = candleStandPos + glm::vec3(0.0f, 1.5f, 0.0f);

    glm::vec3 flameLightColor = glm::vec3(1.0f, 0.7f, 0.3f);
    if (horrorOn) flameLightColor = flameLightColor * (rand() % 100 / 100.0f);
    setPointLight(shader, 0, flameLightPosition, flameLightColor);

    for (int wispIndex = 0; wispIndex < 3; wispIndex++)
    {
        float wispAngle = secondsSinceStart + wispIndex;

        glm::vec3 wispPosition = wispCircleCenters[wispIndex]
            + glm::vec3(cos(wispAngle) * wispCircleRadius, 0.0f, sin(wispAngle) * wispCircleRadius);

        glm::vec3 wispColor = glm::vec3(0.3f, 0.8f, 0.9f);
        if (lightColorAnimationOn)
            wispColor = glm::vec3(sin(wispAngle), cos(wispAngle), 1.0f) * 0.5f + 0.5f;
        if (horrorOn)
            wispColor = glm::vec3(1.0f, 0.0f, 0.0f);

        setPointLight(shader, wispIndex + 1, wispPosition, wispColor * 0.5f);
    }

    bool flashlightShining = flashlightOn;
    if (horrorOn && rand() % 100 < 15) flashlightShining = false;

    shader.setBool("flashlightOn", flashlightShining);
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
