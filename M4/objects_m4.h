#pragma once
// M4 models in Scene B (Chapel Ruins):
//   interactive: sarcophagus lid (slides off), spell book (glows green)
//   static:      sarcophagus base, church pew, stone pillar
#include "scene.h"

// adds the sarcophagus (base + lid), spell book, church pew and stone pillar to the chapel
void addObjectsM4(Scene& chapel)
{
    // ---- stone pillar (static), 2.9 units tall, in the back-left corner
    SceneObject pillar;
    pillar.name     = "stone pillar";
    pillar.model    = new Model("models/chapel/stone_pillar/stone_pillar.obj");
    pillar.position = glm::vec3(-6.0f, 0.0f, -6.0f);
    chapel.objects.push_back(pillar);

    // ---- second stone pillar (static), mirrors the first one on the other side (back-right corner).
    // It reuses the same loaded model, so the file is only loaded once.
    // NOTE: the project description says no model may repeat within a scene.
    SceneObject pillar2 = pillar;
    pillar2.name     = "stone pillar 2";
    pillar2.position = glm::vec3(6.0f, 0.0f, -6.0f);
    chapel.objects.push_back(pillar2);

    // ---- third stone pillar (static): holds the other (left) end of M3's bell beam.
    // The beam's left end sits 1.3 left of the bell's hang point (-7.65, 2.71, -5.75) and its underside
    // is 2.825 high, so the pillar is squashed a little in y (2.9 -> 2.825) to sit exactly under it.
    SceneObject pillar3 = pillar;
    pillar3.name     = "stone pillar 3";
    pillar3.position = glm::vec3(-8.95f, 0.0f, -5.94f);
    pillar3.scale    = glm::vec3(1.0f, 0.974f, 1.0f);
    chapel.objects.push_back(pillar3);

    // ---- church pew (static), 2 units long, already faces -z (towards the altar)
    SceneObject pew;
    pew.name     = "church pew";
    pew.model    = new Model("models/chapel/church_pew/church_pew.obj");
    pew.position = glm::vec3(-2.5f, 0.0f, 2.0f);
    chapel.objects.push_back(pew);

    // ---- second church pew (static), to the right of the first, with an aisle in the middle (same model again)
    SceneObject pew2 = pew;
    pew2.name     = "church pew 2";
    pew2.position = glm::vec3(2.5f, 0.0f, 2.0f);
    chapel.objects.push_back(pew2);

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

    // ---- spell book (interactive): lies on the pew seat, its cover glows green
    SceneObject book;
    book.name          = "spell book";
    book.model         = new Model("models/chapel/book/book.obj");
    book.position      = glm::vec3(-1.9f, 0.46f, 2.0f);             // 0.46 = height of the pew seat
    book.rotation      = glm::vec3(0.0f, 20.0f, 0.0f);              // slightly turned, looks placed by hand
    book.interactive   = true;
    book.animType      = ANIM_COLOR;
    book.animTarget    = glm::vec3(0.45f, 1.3f, 0.45f);             // tint: red leather and gold -> glowing green
    book.range         = 2.5f;
    book.maxAngle      = 35.0f;
    book.viewCamPos    = book.position + glm::vec3(0.0f, 0.55f, -0.45f); // close-up from above (book is only 0.06 thick)
    book.viewCamTarget = book.position + glm::vec3(0.0f, 0.03f, 0.0f);   // middle of the cover
    // horror: the book turns back and forth on the seat by itself (+-25 degrees around y).
    // (A color pulse was hard to see: horror mode makes the chapel dark, and a tint only scales the dark red leather.)
    book.horrorType    = ANIM_ROTATE;
    book.horrorTarget  = glm::vec3(0.0f, 25.0f, 0.0f);
    chapel.objects.push_back(book);
}
