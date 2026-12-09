#pragma once
// M2 models in Scene A (Cemetery Grounds): lantern, scarecrow (interactive), angel statue, wooden fence (static)
#include "scene.h"

// adds the lantern, scarecrow, angel statue and wooden fence to the cemetery
void addObjectsM2(Scene& cemetery)
{
    // Lantern (interactive): glow color changes to ghostly green. Sits where M3 puts point light 0.
    SceneObject lantern;
    lantern.name          = "Lantern";
    lantern.model         = new Model("models/cemetery/lantern/lantern-glass.obj");
    lantern.position      = glm::vec3(-4.0f, 0.0f, -4.0f); // TODO: sync with M3's point light 0 at the merge
    lantern.interactive   = true;
    lantern.animType      = ANIM_COLOR;
    lantern.animTarget    = glm::vec3(0.4f, 1.0f, 0.5f);   // ghostly green
    lantern.range         = 3.0f;
    lantern.maxAngle      = 35.0f;
    lantern.viewCamPos    = lantern.position + glm::vec3(0.0f, 1.6f, 2.0f);
    lantern.viewCamTarget = lantern.position + glm::vec3(0.0f, 0.8f, 0.0f);
    lantern.horrorType    = ANIM_COLOR;                    // horror: color pulses
    lantern.horrorTarget  = glm::vec3(0.4f, 1.0f, 0.5f);
    cemetery.objects.push_back(lantern);

    // Scarecrow (interactive): spins around y while active
    SceneObject scarecrow;
    scarecrow.name          = "Scarecrow";
    scarecrow.model         = new Model("models/cemetery/scarecrow/scarecrow.obj");
    scarecrow.position      = glm::vec3(6.0f, 0.0f, -6.0f);
    scarecrow.interactive   = true;
    scarecrow.animType      = ANIM_SPIN;
    scarecrow.animTarget    = glm::vec3(0.0f, 1.0f, 0.0f); // spin axis = y
    scarecrow.range         = 3.0f;
    scarecrow.maxAngle      = 35.0f;
    scarecrow.viewCamPos    = scarecrow.position + glm::vec3(0.0f, 1.8f, 2.5f);
    scarecrow.viewCamTarget = scarecrow.position + glm::vec3(0.0f, 1.2f, 0.0f);
    scarecrow.horrorType    = ANIM_ROTATE;                 // horror: slowly turns to face the player
    scarecrow.horrorTarget  = glm::vec3(0.0f, 180.0f, 0.0f);
    cemetery.objects.push_back(scarecrow);

    // Angel statue (static)
    SceneObject angel;
    angel.name     = "AngelStatue";
    angel.model    = new Model("models/cemetery/angel_statue/angel_statue.obj");
    angel.position = glm::vec3(-8.0f, 1.0f, 4.0f);
    angel.rotation = glm::vec3(0.0f, 45.0f, 0.0f);
    cemetery.objects.push_back(angel);

    // Wooden fence (static): a long section along the back of the cemetery
    SceneObject fence;
    fence.name     = "WoodenFence";
    fence.model    = new Model("models/cemetery/wooden_fence/wooden_fence.obj");
    fence.position = glm::vec3(0.0f, 0.0f, -12.0f);
    fence.rotation = glm::vec3(-90.0f, 90.0f, 0.0f); // Z-up -> Y-up, then +90 deg Y to run along X
    fence.scale    = glm::vec3(0.067f);             // 120 units -> ~8 run, ~1.3 tall
    cemetery.objects.push_back(fence);
}