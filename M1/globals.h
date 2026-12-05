#pragma once
#include <glm/glm.hpp>
#include "camera.h"

// ---- defined once in main.cpp, used by everyone ----
extern Camera camera;           // the lab Camera; M2 sets its Position/Yaw/Pitch every frame
extern float deltaTime;         // seconds since last frame
extern int   currentScene;      // 0 = Cemetery Grounds, 1 = Chapel Ruins
extern bool  horrorOn;          // toggled by H (M4)
extern bool  inInteraction;     // true while an interaction is running (blocks WASD, view keys)

extern glm::vec3 playerPos;     // player feet position on the ground (y = 0)
extern float     playerYaw;     // degrees, the direction the player faces (set by M2 arrows)
extern float     lookPitch;     // degrees, up/down look (set by M2 arrows)

enum CameraMode { CAM_FIRST_PERSON, CAM_THIRD_PERSON, CAM_TOP, CAM_FRONT, CAM_SIDE };
extern CameraMode camMode;
