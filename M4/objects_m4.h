#pragma once
// M4 models in Scene B (Chapel Ruins):
//   interactive: sarcophagus lid (slides off), potion bottle (turns green)
//   static:      sarcophagus base, church pew, stone pillar
#include "scene.h"

// adds the sarcophagus (base + lid), potion bottle, church pew and stone pillar to the chapel
void addObjectsM4(Scene& chapel)
{
    // ---- stone pillar (static), 2.9 units tall, in the back-left corner
    SceneObject pillar;
    pillar.name     = "stone pillar";
    pillar.model    = new Model("models/chapel/stone_pillar/stone_pillar.obj");
    pillar.position = glm::vec3(-6.0f, 0.0f, -6.0f);
    chapel.objects.push_back(pillar);

    // ---- church pew (static), 2 units long, already faces -z (towards the altar)
    SceneObject pew;
    pew.name     = "church pew";
    pew.model    = new Model("models/chapel/church_pew/church_pew.obj");
    pew.position = glm::vec3(-2.5f, 0.0f, 2.0f);
    chapel.objects.push_back(pew);

    // ---- sarcophagus base (static); the lid below uses the SAME position so they line up
    glm::vec3 sarcPos = glm::vec3(5.0f, 0.0f, -4.0f);

    SceneObject sarcBase;
    sarcBase.name     = "sarcophagus";
    sarcBase.model    = new Model("models/chapel/sarcophagus/sarcophagus.obj");
    sarcBase.position = sarcPos;
    chapel.objects.push_back(sarcBase);

    // ---- sarcophagus lid (interactive): slides sideways off the base
    SceneObject lid;
    lid.name          = "sarcophagus lid";
    lid.model         = new Model("models/chapel/sarcophagus/sarcophagus_lid.obj");
    lid.position      = sarcPos;
    lid.interactive   = true;
    lid.animType      = ANIM_TRANSLATE;
    lid.animTarget    = glm::vec3(0.0f, 0.0f, 0.8f);           // slides 0.8 units along +z
    lid.range         = 3.0f;                                  // player must be within 3 units
    lid.maxAngle      = 35.0f;                                 // and facing it within 35 degrees
    lid.viewCamPos    = sarcPos + glm::vec3(2.5f, 2.0f, 2.5f); // camera above and to the side
    lid.viewCamTarget = sarcPos + glm::vec3(0.0f, 0.8f, 0.0f); // looks at the top of the base
    lid.horrorType    = ANIM_TRANSLATE;                        // horror: lid rattles by itself
    lid.horrorTarget  = glm::vec3(0.0f, 0.06f, 0.12f);
    chapel.objects.push_back(lid);

    // ---- potion bottle (interactive): sits on the pew seat, the potion turns green
    SceneObject bottle;
    bottle.name          = "potion bottle";
    bottle.model         = new Model("models/chapel/potion_bottle/potion_bottle.obj");
    bottle.position      = glm::vec3(-1.9f, 0.46f, 2.0f);           // 0.46 = height of the pew seat
    bottle.interactive   = true;
    bottle.animType      = ANIM_COLOR;
    bottle.animTarget    = glm::vec3(0.45f, 1.3f, 0.45f);           // tint: purple potion -> green
    bottle.range         = 2.5f;
    bottle.maxAngle      = 35.0f;
    bottle.viewCamPos    = bottle.position + glm::vec3(0.0f, 0.4f, -0.9f);  // close-up in front
    bottle.viewCamTarget = bottle.position + glm::vec3(0.0f, 0.28f, 0.0f); // middle of the bottle
    bottle.horrorType    = ANIM_COLOR;                                     // horror: pulses pink
    bottle.horrorTarget  = glm::vec3(1.5f, 0.6f, 1.5f);
    chapel.objects.push_back(bottle);
}
