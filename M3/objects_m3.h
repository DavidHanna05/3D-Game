#pragma once

#include "scene.h"

void addObjectsM3(Scene& chapel)
{

    glm::vec3 bellHangPos = glm::vec3(-7.65f, 2.71f, -5.75f);

    SceneObject bell;
    bell.name = "church_bell";
    bell.model = tryLoadModel("models/chapel/church_bell/church_bell.obj");
    bell.position = bellHangPos;
    bell.rotation = glm::vec3(0.0f, -45.0f, 0.0f);
    bell.scale = glm::vec3(0.55f);
    bell.interactive = true;
    bell.animType = ANIM_ROTATE;
    bell.animTarget = glm::vec3(25.0f, 0.0f, 0.0f);
    bell.range = 4.5f;
    bell.maxAngle = 35.0f;
    bell.viewCamPos = bellHangPos + glm::vec3(3.0f, -1.0f, 3.0f);
    bell.viewCamTarget = bellHangPos + glm::vec3(0.0f, -1.4f, 0.0f);
    bell.horrorType = ANIM_ROTATE;
    bell.horrorTarget = glm::vec3(10.0f, 0.0f, 0.0f);
    chapel.objects.push_back(bell);

    SceneObject beam;
    beam.name = "bell_beam";
    beam.model = tryLoadModel("models/chapel/church_bell/beam_bell.obj");
    beam.position = bellHangPos;
    beam.rotation = bell.rotation;
    beam.scale = bell.scale;
    chapel.objects.push_back(beam);

    SceneObject candle;
    candle.name = "candle_stand";
    candle.model = tryLoadModel("models/chapel/candle_stand/candle_stand.obj");
    candle.position = candleStandPos;
    candle.scale = glm::vec3(1.6f);
    candle.interactive = true;
    candle.animType = ANIM_SCALE;
    candle.animTargetScale = 1.6f;
    candle.range = 3.0f;
    candle.maxAngle = 35.0f;
    candle.viewCamPos = candle.position + glm::vec3(0.0f, 1.5f, 3.5f);
    candle.viewCamTarget = candle.position + glm::vec3(0.0f, 1.2f, 0.0f);
    candle.horrorType = ANIM_SCALE;
    candle.horrorTarget = glm::vec3(0.15f);
    chapel.objects.push_back(candle);

    SceneObject altar;
    altar.name = "altar";
    altar.model = tryLoadModel("models/chapel/altar/altar.obj");
    altar.position = glm::vec3(0.0f, 0.0f, -8.5f);
    altar.scale = glm::vec3(0.3f);
    chapel.objects.push_back(altar);

    SceneObject wall;
    wall.name = "broken_wall";
    wall.model = tryLoadModel("models/chapel/broken_wall/broken_wall.obj");
    wall.position = glm::vec3(0.0f, 0.0f, -11.5f);
    wall.scale = glm::vec3(4.0f);
    chapel.objects.push_back(wall);
}
