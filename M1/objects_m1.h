#pragma once
// M1 models in Scene A (Cemetery Grounds): iron gate, coffin (interactive), tombstone, dead tree (static)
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

    // Use the textured gravekeeper asset; its MTL references Textures/colormap.png.
    playerModel = tryLoadModel("models/player/gravekeeper/gravekeeper.obj");

    // 1. Iron gate (interactive: rotation - left & right doors)
    SceneObject gate;
    gate.name = "iron_gate";
    gate.model = tryLoadModel("models/cemetery/iron_gate/gate.obj");
    gate.position = glm::vec3(-2.1f, 0.0f, 12.0f);
    gate.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    gate.scale = glm::vec3(0.002f);
    gate.interactive = true;
    gate.animType = ANIM_ROTATE;
    gate.animTarget = glm::vec3(0.0f, 0.0f, -100.0f);
    gate.range = 3.5f;
    gate.maxAngle = 40.0f;
    gate.viewCamPos = glm::vec3(0.0f, 2.0f, 16.0f);
    gate.viewCamTarget = glm::vec3(0.0f, 1.0f, 12.0f);
    gate.horrorType = ANIM_ROTATE;
    gate.horrorTarget = glm::vec3(0.0f, 0.0f, 15.0f);
    cemetery.objects.push_back(gate);

    SceneObject gateRight = gate;
    gateRight.name = "iron_gate_right";
    gateRight.position = glm::vec3(2.1f, 0.0f, 12.0f);
    gateRight.rotation = glm::vec3(-90.0f, 0.0f, 180.0f);
    gateRight.animTarget = glm::vec3(0.0f, 0.0f, 100.0f);
    gateRight.horrorTarget = glm::vec3(0.0f, 0.0f, -15.0f);
    cemetery.objects.push_back(gateRight);

    // 2. Coffin (base static + lid interactive: translation)
    SceneObject coffinBase;
    coffinBase.name = "coffin_base";
    coffinBase.model = tryLoadModel("models/cemetery/coffin/base/source/coffin-base.obj");
    coffinBase.position = glm::vec3(-5.0f, 0.9f, 0.0f);
    coffinBase.scale = glm::vec3(0.06f);
    cemetery.objects.push_back(coffinBase);

    SceneObject coffin;
    coffin.name = "coffin";
    coffin.model = tryLoadModel("models/cemetery/coffin/lid/coffin-lid.obj");
    coffin.position = glm::vec3(-5.0f, 0.9f, 0.0f);
    coffin.scale = glm::vec3(0.06f);
    coffin.interactive = true;
    coffin.animType = ANIM_TRANSLATE;
    coffin.animTarget = glm::vec3(1.2f, 0.0f, 0.0f);
    coffin.range = 3.0f;
    coffin.maxAngle = 35.0f;
    coffin.viewCamPos = glm::vec3(-5.0f, 2.5f, 4.0f);
    coffin.viewCamTarget = coffin.position + glm::vec3(0.0f, 0.5f, 0.0f);
    coffin.horrorType = ANIM_TRANSLATE;
    coffin.horrorTarget = glm::vec3(0.15f, 0.0f, 0.0f);
    cemetery.objects.push_back(coffin);

    // 3. Tombstone (static)
    SceneObject tombstone;
    tombstone.name = "tombstone";
    tombstone.model = tryLoadModel("models/cemetery/tombstone/replacement/Tombstone_1.obj");
    tombstone.position = glm::vec3(4.0f, 0.0f, -3.0f);
    tombstone.scale = glm::vec3(0.5f);
    cemetery.objects.push_back(tombstone);

    // 4. Dead tree (static)
    SceneObject tree;
    tree.name = "dead_tree";
    tree.model = tryLoadModel("models/cemetery/dead_tree/dry_branches_medium_01_4k.fbx");
    tree.position = glm::vec3(-8.0f, 6.0f, -6.0f);
    tree.scale = glm::vec3(10.0f);
    cemetery.objects.push_back(tree);
}
