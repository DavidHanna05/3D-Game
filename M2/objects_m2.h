#pragma once

#include "scene.h"

void addObjectsM2(Scene& cemetery)
{

    SceneObject lantern;
    lantern.name          = "Lantern";
    lantern.model         = new Model("models/cemetery/lantern/lantern.obj");
    lantern.position      = glm::vec3(-0.4f, 0.0f, 1.2f);
    lantern.scale         = glm::vec3(0.5f);
    lantern.interactive   = true;
    lantern.animType      = ANIM_TRANSLATE;
    lantern.animTarget    = glm::vec3(0.0f, 0.5f, 0.0f);
    lantern.animGlow      = glm::vec3(2.2f, 1.8f, 0.5f);
    lantern.range         = 3.0f;
    lantern.maxAngle      = 35.0f;
    lantern.viewCamPos    = lantern.position + glm::vec3(0.0f, 1.6f, 2.0f);
    lantern.viewCamTarget = lantern.position + glm::vec3(0.0f, 0.8f, 0.0f);
    lantern.horrorType    = ANIM_COLOR;
    lantern.horrorTarget  = glm::vec3(0.4f, 1.0f, 0.5f);
    cemetery.objects.push_back(lantern);

    SceneObject scarecrow;
    scarecrow.name          = "Scarecrow";
    scarecrow.model         = new Model("models/cemetery/scarecrow/scarecrow.obj");
    scarecrow.position      = glm::vec3(0.0f, 0.0f, -3.0f);
    scarecrow.interactive   = true;
    scarecrow.animType      = ANIM_SPIN;
    scarecrow.animTarget    = glm::vec3(0.0f, 1.0f, 0.0f);
    scarecrow.range         = 3.0f;
    scarecrow.maxAngle      = 35.0f;
    scarecrow.viewCamPos    = scarecrow.position + glm::vec3(0.0f, 1.8f, 2.5f);
    scarecrow.viewCamTarget = scarecrow.position + glm::vec3(0.0f, 1.2f, 0.0f);
    scarecrow.horrorType    = ANIM_ROTATE;
    scarecrow.horrorTarget  = glm::vec3(0.0f, 180.0f, 0.0f);
    cemetery.objects.push_back(scarecrow);

    SceneObject angel;
    angel.name     = "AngelStatue";
    angel.model    = new Model("models/cemetery/angel_statue/angel_statue.obj");
    angel.position = glm::vec3(-3.6f, 1.0f, -1.5f);
    angel.rotation = glm::vec3(0.0f, 45.0f, 0.0f);
    cemetery.objects.push_back(angel);

    SceneObject fence;
    fence.name     = "WoodenFence";
    fence.model    = new Model("models/cemetery/wooden_fence/wooden_fence.obj");
    fence.position = glm::vec3(0.0f, 0.0f, -8.5f);
    fence.rotation = glm::vec3(0.0f, 90.0f, 0.0f);
    fence.scale    = glm::vec3(0.01675f);
    cemetery.objects.push_back(fence);
}
