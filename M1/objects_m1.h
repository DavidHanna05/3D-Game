#pragma once
// M1 models in Scene A (Cemetery Grounds): iron gate, coffin lid (interactive), coffin body, tombstone, dead tree (static)
#include <fstream>
#include "scene.h"
#include "player.h"

// loads a Model only if the file exists on disk, otherwise returns nullptr
inline Model* tryLoadModel(const char* path)
{
    std::ifstream f(path);
    if (!f.good()) return nullptr;
    return new Model(path);
}

// adds the iron gate, coffin, tombstone, dead tree, player model and both grounds
inline void addObjectsM1(Scene& cemetery)
{
    cemetery.name = "Cemetery Grounds";
    cemetery.minXZ = glm::vec2(-15.0f, -15.0f);
    cemetery.maxXZ = glm::vec2(15.0f, 15.0f);
    cemetery.spawnPos = glm::vec3(0.0f, 0.0f, 10.0f);
    cemetery.ground = tryLoadModel("models/ground/cemetery_ground/ground.obj");

    scenes[1].name = "Chapel Ruins";
    scenes[1].minXZ = glm::vec2(-12.0f, -12.0f);
    scenes[1].maxXZ = glm::vec2(12.0f, 12.0f);
    scenes[1].spawnPos = glm::vec3(0.0f, 0.0f, 8.0f);
    scenes[1].ground = tryLoadModel("models/ground/chapel_floor/ground.obj");

    playerModel = tryLoadModel("models/player/gravekeeper/gravekeeper.obj");

    // 1. Iron gate (interactive: rotation)
    SceneObject gate;
    gate.name = "iron_gate";
    gate.model = tryLoadModel("models/cemetery/iron_gate/iron_gate.obj");
    gate.position = glm::vec3(0.0f, 0.0f, 12.0f);
    gate.scale = glm::vec3(1.5f);
    gate.interactive = true;
    gate.animType = ANIM_ROTATE;
    gate.animTarget = glm::vec3(0.0f, -100.0f, 0.0f);
    gate.range = 3.5f;
    gate.maxAngle = 40.0f;
    gate.viewCamPos = glm::vec3(2.5f, 2.0f, 15.5f);
    gate.viewCamTarget = gate.position + glm::vec3(0.0f, 1.0f, 0.0f);
    gate.horrorType = ANIM_ROTATE;
    gate.horrorTarget = glm::vec3(0.0f, 15.0f, 0.0f);
    cemetery.objects.push_back(gate);

    // 2. Coffin: standing wooden coffin = body (static) + lid (interactive: rotation, opens like a door)
    glm::vec3 coffinPos = glm::vec3(-5.0f, 0.0f, 0.0f);    // front faces +z (towards the spawn point)

    SceneObject coffin;
    coffin.name = "coffin";
    coffin.model = tryLoadModel("models/cemetery/coffin/coffin.obj");
    coffin.position = coffinPos;
    cemetery.objects.push_back(coffin);

    // the lid's origin is on its hinge, so it is placed at the hinge point and rotating it around y opens it
    SceneObject coffinLid;
    coffinLid.name = "coffin lid";
    coffinLid.model = tryLoadModel("models/cemetery/coffin/coffin_lid.obj");
    coffinLid.position = coffinPos + glm::vec3(-0.35f, 0.0f, 0.453f); // hinge point (left front edge)
    coffinLid.interactive = true;
    coffinLid.animType = ANIM_ROTATE;
    coffinLid.animTarget = glm::vec3(0.0f, -110.0f, 0.0f);            // swings open 110 degrees
    coffinLid.range = 3.0f;
    coffinLid.maxAngle = 35.0f;
    coffinLid.viewCamPos = coffinPos + glm::vec3(0.8f, 1.2f, 2.8f);   // in front, slightly to the right
    coffinLid.viewCamTarget = coffinPos + glm::vec3(0.0f, 1.0f, 0.2f); // middle of the coffin
    coffinLid.horrorType = ANIM_TRANSLATE;                            // horror: lid knocks up and down
    coffinLid.horrorTarget = glm::vec3(0.0f, 0.06f, 0.0f);
    cemetery.objects.push_back(coffinLid);

    // 3. Tombstone (static)
    SceneObject tombstone;
    tombstone.name = "tombstone";
    tombstone.model = tryLoadModel("models/cemetery/tombstone/tombstone.obj");
    tombstone.position = glm::vec3(4.0f, 0.0f, -3.0f);
    tombstone.scale = glm::vec3(1.5f);
    cemetery.objects.push_back(tombstone);

    // 4. Dead tree (static)
    SceneObject tree;
    tree.name = "dead_tree";
    tree.model = tryLoadModel("models/cemetery/dead_tree/dry_branches_medium_01_4k.fbx");
    tree.position = glm::vec3(-8.0f, 0.0f, -6.0f);
    tree.scale = glm::vec3(1.5f);
    cemetery.objects.push_back(tree);
}
