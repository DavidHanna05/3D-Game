#pragma once
#include <glm/glm.hpp>
#include "camera.h"

extern Camera camera;
extern float deltaTime;
extern int   currentScene;
extern bool  horrorOn;
extern bool  inInteraction;

extern glm::vec3 playerPos;
extern float     playerYaw;
extern float     lookPitch;

enum CameraMode { CAM_FIRST_PERSON, CAM_THIRD_PERSON, CAM_TOP, CAM_FRONT, CAM_SIDE };
extern CameraMode camMode;
