#pragma once
// M3 models in Scene B (Chapel Ruins): church bell, candle stand (interactive), altar, broken wall (static)
#include "scene.h"

// adds the church bell, candle stand, altar and broken wall to the chapel
void addObjectsM3(Scene& chapel)
{
    // 1. Church bell (interactive: rotation) + its wooden beam
    // both files share the same origin: the point where the chains meet the beam
    // the beam's right end rests on top of M4's stone pillar at (-6, 0, -6), whose top is 2.9 high:
    // with scale 0.55 the beam's right end is 1.65 to the right of, 0.19 above and 0.25 behind the hang point
    glm::vec3 bellHangPos = glm::vec3(-7.65f, 2.71f, -5.75f); // swing point; the bell still clears the floor (about 0.25)

    SceneObject bell;
    bell.name = "church_bell";
    bell.model = tryLoadModel("models/chapel/church_bell/church_bell.obj");
    bell.position = bellHangPos;
    bell.rotation = glm::vec3(0.0f, -45.0f, 0.0f);    // turns the beam so it runs along x
    bell.scale = glm::vec3(0.55f);                    // bell hangs about 2.45 below the beam
    bell.interactive = true;
    bell.animType = ANIM_ROTATE;
    bell.animTarget = glm::vec3(25.0f, 0.0f, 0.0f);   // swings around the beam (x axis)
    bell.range = 4.5f;                                // the bell hangs 3.1 up, so 3D distance is larger
    bell.maxAngle = 35.0f;
    bell.viewCamPos = bellHangPos + glm::vec3(3.0f, -1.0f, 3.0f);
    bell.viewCamTarget = bellHangPos + glm::vec3(0.0f, -1.4f, 0.0f);
    bell.horrorType = ANIM_ROTATE;
    bell.horrorTarget = glm::vec3(10.0f, 0.0f, 0.0f); // swings by itself
    chapel.objects.push_back(bell);

    SceneObject beam;                                 // static part of the bell model, not counted as its own model
    beam.name = "bell_beam";
    beam.model = tryLoadModel("models/chapel/church_bell/beam_bell.obj");
    beam.position = bellHangPos;
    beam.rotation = bell.rotation;
    beam.scale = bell.scale;
    chapel.objects.push_back(beam);

    // 2. Candle stand (interactive: scaling)
    SceneObject candle;
    candle.name = "candle_stand";
    candle.model = tryLoadModel("models/chapel/candle_stand/candle_stand.obj");
    candle.position = candleStandPos;                // same spot as point light 0 (lights.h)
    candle.scale = glm::vec3(1.6f);                  // model is 1 tall, so about 1.6 tall
    candle.interactive = true;
    candle.animType = ANIM_SCALE;
    candle.animTargetScale = 1.6f;                   // grows taller and wider
    candle.range = 3.0f;
    candle.maxAngle = 35.0f;
    candle.viewCamPos = candle.position + glm::vec3(0.0f, 1.5f, 3.5f);
    candle.viewCamTarget = candle.position + glm::vec3(0.0f, 1.2f, 0.0f);
    candle.horrorType = ANIM_SCALE;
    candle.horrorTarget = glm::vec3(0.15f);          // small size flicker
    chapel.objects.push_back(candle);

    // 3. Altar (static)
    SceneObject altar;
    altar.name = "altar";
    altar.model = tryLoadModel("models/chapel/altar/altar.obj");
    altar.position = glm::vec3(0.0f, 0.0f, -8.5f);   // centrepiece in front of the back wall
    altar.scale = glm::vec3(0.3f);                   // model is about 14 wide and 10 tall, so about 4 wide and 3 tall
    chapel.objects.push_back(altar);

    // 4. Broken wall (static)
    SceneObject wall;
    wall.name = "broken_wall";
    wall.model = tryLoadModel("models/chapel/broken_wall/broken_wall.obj");
    wall.position = glm::vec3(0.0f, 0.0f, -11.5f);   // back edge of the chapel
    wall.scale = glm::vec3(4.0f);                    // model is 2 x 1.31, so about 8 wide and 5 tall
    chapel.objects.push_back(wall);
}
