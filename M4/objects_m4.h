#pragma once

#include "scene.h"

void addObjectsM4(Scene& chapel)
{

    SceneObject pillar;
    pillar.name     = "stone pillar";
    pillar.model    = new Model("models/chapel/stone_pillar/stone_pillar.obj");
    pillar.position = glm::vec3(-6.0f, 0.0f, -6.0f);
    chapel.objects.push_back(pillar);

    SceneObject pillar2 = pillar;
    pillar2.name     = "stone pillar 2";
    pillar2.position = glm::vec3(6.0f, 0.0f, -6.0f);
    chapel.objects.push_back(pillar2);

    SceneObject pillar3 = pillar;
    pillar3.name     = "stone pillar 3";
    pillar3.position = glm::vec3(-8.95f, 0.0f, -5.94f);
    pillar3.scale    = glm::vec3(1.0f, 0.974f, 1.0f);
    chapel.objects.push_back(pillar3);

    SceneObject pew;
    pew.name     = "church pew";
    pew.model    = new Model("models/chapel/church_pew/church_pew.obj");
    pew.position = glm::vec3(-2.5f, 0.0f, 2.0f);
    chapel.objects.push_back(pew);

    SceneObject pew2 = pew;
    pew2.name     = "church pew 2";
    pew2.position = glm::vec3(2.5f, 0.0f, 2.0f);
    chapel.objects.push_back(pew2);

    glm::vec3 sarcPos = glm::vec3(5.0f, 0.0f, -4.0f);

    SceneObject sarcBase;
    sarcBase.name     = "sarcophagus";
    sarcBase.model    = new Model("models/chapel/sarcophagus/sarcophagus.obj");
    sarcBase.position = sarcPos;
    chapel.objects.push_back(sarcBase);

    SceneObject lid;
    lid.name          = "sarcophagus lid";
    lid.model         = new Model("models/chapel/sarcophagus/sarcophagus_lid.obj");
    lid.position      = sarcPos;
    lid.interactive   = true;
    lid.animType      = ANIM_TRANSLATE;
    lid.animTarget    = glm::vec3(0.0f, 0.0f, 0.8f);
    lid.range         = 3.0f;
    lid.maxAngle      = 35.0f;
    lid.viewCamPos    = sarcPos + glm::vec3(2.5f, 2.0f, 2.5f);
    lid.viewCamTarget = sarcPos + glm::vec3(0.0f, 0.8f, 0.0f);
    lid.horrorType    = ANIM_TRANSLATE;
    lid.horrorTarget  = glm::vec3(0.0f, 0.06f, 0.12f);
    chapel.objects.push_back(lid);

    SceneObject book;
    book.name          = "spell book";
    book.model         = new Model("models/chapel/book/book.obj");
    book.position      = glm::vec3(-1.9f, 0.46f, 2.0f);
    book.rotation      = glm::vec3(0.0f, 20.0f, 0.0f);
    book.interactive   = true;
    book.animType      = ANIM_COLOR;
    book.animTarget    = glm::vec3(0.45f, 1.3f, 0.45f);
    book.range         = 2.5f;
    book.maxAngle      = 35.0f;
    book.viewCamPos    = book.position + glm::vec3(0.0f, 0.55f, -0.45f);
    book.viewCamTarget = book.position + glm::vec3(0.0f, 0.03f, 0.0f);

    book.horrorType    = ANIM_ROTATE;
    book.horrorTarget  = glm::vec3(0.0f, 25.0f, 0.0f);
    chapel.objects.push_back(book);
}
