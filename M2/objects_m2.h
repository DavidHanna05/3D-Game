#pragma once
// M2 models in Scene A (Cemetery Grounds): lantern, scarecrow (interactive), angel statue, wooden fence (static)
#include "scene.h"

// adds the lantern, scarecrow, angel statue and wooden fence to the cemetery
void addObjectsM2(Scene& cemetery)
{
    // Lantern (interactive): floats up and glows warm yellow. Sits where M3 puts point light 0.
    SceneObject lantern;
    lantern.name          = "Lantern";
    lantern.model         = new Model("models/cemetery/lantern/lantern.obj"); // "Lantern" by Skrisilence, CC-BY-4.0 (Sketchfab)
    lantern.position      = glm::vec3(-0.4f, 0.0f, 1.2f);  // in front of the coffin's foot end (same as lanternPos in M3/lights.h)
    lantern.scale         = glm::vec3(0.5f);               // model is 2 units tall -> 1.0
    lantern.interactive   = true;
    lantern.animType      = ANIM_TRANSLATE;
    lantern.animTarget    = glm::vec3(0.0f, 0.5f, 0.0f);   // floats 0.5 up
    lantern.animGlow      = glm::vec3(2.2f, 1.8f, 0.5f);   // glows yellow (above 1 = brighter than lit)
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
    scarecrow.position      = glm::vec3(0.0f, 0.0f, -3.0f);  // right of the tombstone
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
    angel.position = glm::vec3(-3.6f, 1.0f, -1.5f);  // left of the tombstone (model is off-centre, so its visible centre is about (-4.6, -3))
    angel.rotation = glm::vec3(0.0f, 45.0f, 0.0f);
    cemetery.objects.push_back(angel);

    // Wooden fence (static): a long section along the back of the cemetery
    SceneObject fence;
    fence.name     = "WoodenFence";
    fence.model    = new Model("models/cemetery/wooden_fence/wooden_fence.obj");
    fence.position = glm::vec3(0.0f, 0.0f, -8.5f);  // back edge of the cemetery
    fence.rotation = glm::vec3(0.0f, 90.0f, 0.0f); // was -90 X, +90 X = 0
    fence.scale    = glm::vec3(0.01675f);           // quarter of 0.067
    cemetery.objects.push_back(fence);
}