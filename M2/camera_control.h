#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "globals.h"
#include "scene.h"
#include "horror.h"
#include "audio.h"

static int activeBtn = 3;
static CameraMode lastNormal = CAM_FIRST_PERSON;

static bool  flyActive = false;
static bool  flyReturning = false;
static bool  flyFinished = true;
static float flyTimer = 0.0f;
static glm::vec3 flyFromPos, flyFromTarget, flyToPos, flyToTarget;
const float FLY_TIME = 1.0f;

static void setViewMode(int b)
{
    playSfx("shutter");
    if (b == 0)      camMode = CAM_TOP;
    else if (b == 1) camMode = CAM_FRONT;
    else if (b == 2) camMode = CAM_SIDE;
    else {

        if (camMode == CAM_FIRST_PERSON)      { camMode = CAM_THIRD_PERSON; lastNormal = camMode; }
        else if (camMode == CAM_THIRD_PERSON) { camMode = CAM_FIRST_PERSON; lastNormal = camMode; }
        else                                  camMode = lastNormal;
    }
}

static void getNormalCameraPose(glm::vec3& pos, glm::vec3& target)
{
    Scene& sc = scenes[currentScene];
    float eyeHeight = 1.7f;
    float yawRad   = glm::radians(playerYaw);
    float pitchRad = glm::radians(lookPitch);

    glm::vec3 forward(sin(yawRad) * cos(pitchRad), sin(pitchRad), -cos(yawRad) * cos(pitchRad));

    if (camMode == CAM_FIRST_PERSON) {
        pos    = playerPos + glm::vec3(0.0f, eyeHeight, 0.0f);
        target = pos + forward;
    }
    else if (camMode == CAM_THIRD_PERSON) {
        glm::vec3 back(-sin(yawRad), 0.0f, cos(yawRad));
        pos    = playerPos + back * 3.0f + glm::vec3(0.0f, 4.0f, 0.0f);
        target = playerPos + glm::vec3(0.0f, 2.2f, 0.0f);
    }
    else {

        glm::vec2 center((sc.minXZ.x + sc.maxXZ.x) * 0.5f, (sc.minXZ.y + sc.maxXZ.y) * 0.5f);
        float span = glm::max(sc.maxXZ.x - sc.minXZ.x, sc.maxXZ.y - sc.minXZ.y);
        if (camMode == CAM_TOP) {

            float height = (span * 0.5f) / tan(glm::radians(camera.Zoom * 0.5f)) * 1.3f;
            pos    = glm::vec3(center.x, height, center.y + 0.01f);
            target = glm::vec3(center.x, 0.0f, center.y);
        }
        else if (camMode == CAM_FRONT) {
            pos    = glm::vec3(center.x, span * 0.6f, sc.minXZ.y - span);
            target = glm::vec3(center.x, 0.0f, center.y);
        }
        else {
            pos    = glm::vec3(sc.maxXZ.x + span, span * 0.6f, center.y);
            target = glm::vec3(center.x, 0.0f, center.y);
        }
    }
}

static void lookFromAt(glm::vec3 pos, glm::vec3 target)
{
    glm::vec3 dir = glm::normalize(target - pos);
    dir.y = glm::clamp(dir.y, -1.0f, 1.0f);
    camera.Yaw   = glm::degrees(glm::atan(dir.z, dir.x));
    camera.Pitch = glm::degrees(glm::asin(dir.y));
}

void handleCameraKeys(GLFWwindow* window)
{
    if (inInteraction) return;

    float turn = 90.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  playerYaw -= turn;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) playerYaw += turn;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    lookPitch += turn;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  lookPitch -= turn;
    if (lookPitch > 60.0f)  lookPitch = 60.0f;
    if (lookPitch < -60.0f) lookPitch = -60.0f;

    static bool was1 = false, was2 = false, was3 = false, was4 = false;
    bool k1 = glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS;
    bool k2 = glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS;
    bool k3 = glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS;
    bool k4 = glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS;
    if (k1 && !was1) { activeBtn = 0; setViewMode(0); }
    if (k2 && !was2) { activeBtn = 1; setViewMode(1); }
    if (k3 && !was3) { activeBtn = 2; setViewMode(2); }
    if (k4 && !was4) { activeBtn = 3; setViewMode(3); }
    was1 = k1; was2 = k2; was3 = k3; was4 = k4;
}

void updateCamera()
{
    if (flyActive) {

        flyTimer += deltaTime;
        if (flyReturning)
            getNormalCameraPose(flyToPos, flyToTarget);
        float t = flyTimer / FLY_TIME;
        if (t > 1.0f) t = 1.0f;
        t = t * t * (3.0f - 2.0f * t);
        camera.Position = glm::mix(flyFromPos, flyToPos, t);
        glm::vec3 lookAt = glm::mix(flyFromTarget, flyToTarget, t);
        lookFromAt(camera.Position, lookAt);
        if (flyTimer >= FLY_TIME) { flyActive = false; flyFinished = true; }
    }
    else if (inInteraction && !flyReturning) {

        camera.Position = flyToPos;
        lookFromAt(flyToPos, flyToTarget);
    }
    else {

        glm::vec3 pos, target;
        getNormalCameraPose(pos, target);
        camera.Position = pos;
        lookFromAt(pos, target);
    }
    camera.updateCameraVectors();
    camera.Position += horrorShakeOffset();
}

void startCameraFlyTo(glm::vec3 pos, glm::vec3 target)
{
    flyFromPos    = camera.Position;
    flyFromTarget = camera.Position + camera.Front;
    flyToPos      = pos;
    flyToTarget   = target;
    flyTimer      = 0.0f;
    flyActive     = true;
    flyReturning  = false;
    flyFinished   = false;
}

void startCameraReturn()
{
    glm::vec3 pos, target;
    getNormalCameraPose(pos, target);
    flyFromPos    = camera.Position;
    flyFromTarget = camera.Position + camera.Front;
    flyToPos      = pos;
    flyToTarget   = target;
    flyTimer      = 0.0f;
    flyActive     = true;
    flyReturning  = true;
    flyFinished   = false;
}

bool cameraFlyDone()
{
    return flyFinished;
}
