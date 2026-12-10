#pragma once
// Camera system (M2): FP/TP, Top/Front/Side views, arrow keys, fly-to, camera shake hook
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "globals.h"
#include "scene.h"
#include "horror.h"
#include "audio.h"

// ---- view state ----
static int activeBtn = 3;                        // highlighted button: 0 Top, 1 Front, 2 Side, 3 Perspective
static CameraMode lastNormal = CAM_FIRST_PERSON; // FP/TP mode to return to from a fixed view

// ---- fly-to state (interaction camera, used by M4) ----
static bool  flyActive = false;                  // a fly (to the object or back) is running
static bool  flyReturning = false;               // true when flying back to the normal mode
static bool  flyFinished = true;                 // the last requested fly has completed
static float flyTimer = 0.0f;
static glm::vec3 flyFromPos, flyFromTarget, flyToPos, flyToTarget;
const float FLY_TIME = 1.0f;                     // seconds for one fly (spec: about 1 second)

// sets camMode from a button index: 0 Top, 1 Front, 2 Side, 3 Perspective (toggle FP/TP)
static void setViewMode(int b)
{
    playSfx("shutter");                          // bonus: camera shutter on every view change
    if (b == 0)      camMode = CAM_TOP;
    else if (b == 1) camMode = CAM_FRONT;
    else if (b == 2) camMode = CAM_SIDE;
    else {
        // Perspective: back to normal navigation, toggles First-Person / Third-Person
        if (camMode == CAM_FIRST_PERSON)      { camMode = CAM_THIRD_PERSON; lastNormal = camMode; }
        else if (camMode == CAM_THIRD_PERSON) { camMode = CAM_FIRST_PERSON; lastNormal = camMode; }
        else                                  camMode = lastNormal;
    }
}

// where the camera sits and looks at in the current normal mode
static void getNormalCameraPose(glm::vec3& pos, glm::vec3& target)
{
    Scene& sc = scenes[currentScene];
    float eyeHeight = 1.7f;
    float yawRad   = glm::radians(playerYaw);
    float pitchRad = glm::radians(lookPitch);
    // the player's facing direction (M1 convention: forward = (sin(yaw), 0, -cos(yaw)))
    glm::vec3 forward(sin(yawRad) * cos(pitchRad), sin(pitchRad), -cos(yawRad) * cos(pitchRad));

    if (camMode == CAM_FIRST_PERSON) {
        pos    = playerPos + glm::vec3(0.0f, eyeHeight, 0.0f);          // the player's eyes
        target = pos + forward;
    }
    else if (camMode == CAM_THIRD_PERSON) {
        glm::vec3 back(-sin(yawRad), 0.0f, cos(yawRad));                // behind the player
        pos    = playerPos + back * 3.0f + glm::vec3(0.0f, 4.0f, 0.0f); // high above the shoulder
        target = playerPos + glm::vec3(0.0f, 2.2f, 0.0f);               // just above the player's head
    }
    else {
        // fixed views frame the WHOLE scene (positions from the scene boundaries)
        glm::vec2 center((sc.minXZ.x + sc.maxXZ.x) * 0.5f, (sc.minXZ.y + sc.maxXZ.y) * 0.5f);
        float span = glm::max(sc.maxXZ.x - sc.minXZ.x, sc.maxXZ.y - sc.minXZ.y);
        if (camMode == CAM_TOP) {
            // height so the whole scene fits the screen: half the scene / tan(half the field of view),
            // plus 30% margin for tall objects (they are closer to the camera, so they look bigger)
            float height = (span * 0.5f) / tan(glm::radians(camera.Zoom * 0.5f)) * 1.3f;
            pos    = glm::vec3(center.x, height, center.y + 0.01f);      // small offset keeps Right valid
            target = glm::vec3(center.x, 0.0f, center.y);
        }
        else if (camMode == CAM_FRONT) {
            pos    = glm::vec3(center.x, span * 0.6f, sc.minXZ.y - span);
            target = glm::vec3(center.x, 0.0f, center.y);
        }
        else { // CAM_SIDE
            pos    = glm::vec3(sc.maxXZ.x + span, span * 0.6f, center.y);
            target = glm::vec3(center.x, 0.0f, center.y);
        }
    }
}

// sets camera.Yaw / Pitch so the camera looks from pos at target (camera.h convention)
static void lookFromAt(glm::vec3 pos, glm::vec3 target)
{
    glm::vec3 dir = glm::normalize(target - pos);
    dir.y = glm::clamp(dir.y, -1.0f, 1.0f);
    camera.Yaw   = glm::degrees(glm::atan(dir.z, dir.x));
    camera.Pitch = glm::degrees(glm::asin(dir.y));
}

// arrow keys turn / look (time-based), keys 1-4 switch views
void handleCameraKeys(GLFWwindow* window)
{
    if (inInteraction) return; // view keys are blocked during an interaction

    float turn = 90.0f * deltaTime; // degrees this frame (time-based)
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  playerYaw -= turn; // turn view left
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) playerYaw += turn; // turn view right
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    lookPitch += turn; // look up
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  lookPitch -= turn; // look down
    if (lookPitch > 60.0f)  lookPitch = 60.0f;  // spec: clamp to +-60 degrees
    if (lookPitch < -60.0f) lookPitch = -60.0f;

    // keys 1-4 switch views (once per press)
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

// sets camera.Position / Yaw / Pitch from the current mode (+ horror shake)
void updateCamera()
{
    if (flyActive) {
        // smooth fly toward the stored pose (interaction camera / return)
        flyTimer += deltaTime;
        if (flyReturning)
            getNormalCameraPose(flyToPos, flyToTarget); // destination follows the moving player
        float t = flyTimer / FLY_TIME;
        if (t > 1.0f) t = 1.0f;
        t = t * t * (3.0f - 2.0f * t);                  // smoothstep: soft start and stop
        camera.Position = glm::mix(flyFromPos, flyToPos, t);
        glm::vec3 lookAt = glm::mix(flyFromTarget, flyToTarget, t);
        lookFromAt(camera.Position, lookAt);
        if (flyTimer >= FLY_TIME) { flyActive = false; flyFinished = true; }
    }
    else if (inInteraction && !flyReturning) {
        // arrived at the object: stay there during the whole animation, until startCameraReturn()
        camera.Position = flyToPos;
        lookFromAt(flyToPos, flyToTarget);
    }
    else {
        // normal navigation: position from the current mode every frame
        glm::vec3 pos, target;
        getNormalCameraPose(pos, target);
        camera.Position = pos;
        lookFromAt(pos, target);
    }
    camera.updateCameraVectors();
    camera.Position += horrorShakeOffset(); // M4's camera shake (zero while horror is off)
}

// smoothly moves the camera to pos looking at target (about 1 second)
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

// moves the camera back to the normal navigation mode
void startCameraReturn()
{
    glm::vec3 pos, target;
    getNormalCameraPose(pos, target);            // where the normal mode wants the camera now
    flyFromPos    = camera.Position;
    flyFromTarget = camera.Position + camera.Front;
    flyToPos      = pos;
    flyToTarget   = target;
    flyTimer      = 0.0f;
    flyActive     = true;
    flyReturning  = true;
    flyFinished   = false;
}

// true when the fly-to / return movement has finished
bool cameraFlyDone()
{
    return flyFinished;
}