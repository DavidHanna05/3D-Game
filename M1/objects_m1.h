#pragma once

#include <fstream>
#include <functional>
#include "scene.h"
#include "player.h"

inline Model* tryLoadModel(const char* path)
{
    std::ifstream f(path);
    if (!f.good()) return nullptr;
    return new Model(path);
}

inline void addColorTextures(Model* model, const char* path)
{
    if (model == nullptr) return;

    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);
    if (!scene || !scene->mRootNode) return;

    std::vector<glm::vec3> colors;
    std::function<void(aiNode*)> walk = [&](aiNode* node)
    {
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            aiMaterial* material = scene->mMaterials[scene->mMeshes[node->mMeshes[i]]->mMaterialIndex];
            aiColor3D kd(1.0f, 1.0f, 1.0f);
            material->Get(AI_MATKEY_COLOR_DIFFUSE, kd);
            colors.push_back(glm::vec3(kd.r, kd.g, kd.b));
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++)
            walk(node->mChildren[i]);
    };
    walk(scene->mRootNode);
    if (colors.size() != model->meshes.size()) return;

    for (size_t i = 0; i < model->meshes.size(); i++)
    {
        Mesh& mesh = model->meshes[i];
        if (!mesh.textures.empty()) continue;

        unsigned char pixel[3] = {
            (unsigned char)(colors[i].r * 255.0f),
            (unsigned char)(colors[i].g * 255.0f),
            (unsigned char)(colors[i].b * 255.0f) };

        Texture tex;
        glGenTextures(1, &tex.id);
        glBindTexture(GL_TEXTURE_2D, tex.id);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, pixel);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        tex.type = "texture_diffuse";
        tex.path = "color";
        mesh.textures.push_back(tex);
    }
}

inline void syncGateDoors()
{
    SceneObject* left = nullptr;
    SceneObject* right = nullptr;
    for (SceneObject& o : scenes[0].objects)
    {
        if (o.name == "iron_gate")       left = &o;
        if (o.name == "iron_gate_right") right = &o;
    }
    if (left == nullptr || right == nullptr) return;

    static glm::vec3 lastLeft(0.0f), lastRight(0.0f);
    if (left->animRotation != lastLeft)        right->animRotation = -left->animRotation;
    else if (right->animRotation != lastRight) left->animRotation  = -right->animRotation;
    lastLeft = left->animRotation;
    lastRight = right->animRotation;
}

inline void addObjectsM1(Scene& cemetery)
{
    cemetery.name = "Cemetery Grounds";
    cemetery.minXZ = glm::vec2(-9.0f, -9.0f);
    cemetery.maxXZ = glm::vec2(9.0f, 9.0f);
    cemetery.spawnPos = glm::vec3(0.0f, 0.0f, 7.0f);
    cemetery.ground = tryLoadModel("models/ground/cemetery_ground/ground.obj");

    scenes[1].name = "Chapel Ruins";
    scenes[1].minXZ = glm::vec2(-12.0f, -12.0f);
    scenes[1].maxXZ = glm::vec2(12.0f, 12.0f);
    scenes[1].spawnPos = glm::vec3(0.0f, 0.0f, 8.0f);
    scenes[1].ground = tryLoadModel("models/ground/chapel_floor/ground.obj");

    playerModel = tryLoadModel("models/player/gravedigger/gravedigger.glb");

    SceneObject gate;
    gate.name = "iron_gate";
    gate.model = tryLoadModel("models/cemetery/iron_gate/gate.obj");
    gate.position = glm::vec3(-2.1f, 0.0f, 8.5f);
    gate.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    gate.scale = glm::vec3(0.002f);
    gate.interactive = true;
    gate.animType = ANIM_ROTATE;
    gate.animTarget = glm::vec3(0.0f, 0.0f, -100.0f);
    gate.range = 4.5f;
    gate.maxAngle = 60.0f;
    gate.viewCamPos = glm::vec3(0.0f, 2.0f, 12.5f);
    gate.viewCamTarget = glm::vec3(0.0f, 1.0f, 8.5f);
    gate.horrorType = ANIM_ROTATE;
    gate.horrorTarget = glm::vec3(0.0f, 0.0f, 15.0f);
    cemetery.objects.push_back(gate);

    SceneObject gateRight = gate;
    gateRight.name = "iron_gate_right";
    gateRight.position = glm::vec3(2.1f, 0.0f, 8.5f);
    gateRight.rotation = glm::vec3(-90.0f, 0.0f, 180.0f);
    gateRight.animTarget = glm::vec3(0.0f, 0.0f, 100.0f);
    gateRight.horrorTarget = glm::vec3(0.0f, 0.0f, -15.0f);
    cemetery.objects.push_back(gateRight);

    const float coffinScale = 1.3f;
    glm::vec3 coffinPos = glm::vec3(-1.6f, 0.0f, 0.1f);

    SceneObject coffin;
    coffin.name = "coffin";
    coffin.model = tryLoadModel("models/cemetery/coffin/coffin.obj");
    coffin.position = coffinPos;
    coffin.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    coffin.scale = glm::vec3(coffinScale);
    cemetery.objects.push_back(coffin);

    SceneObject coffinLid;
    coffinLid.name = "coffin lid";
    coffinLid.model = tryLoadModel("models/cemetery/coffin/coffin_lid.obj");
    coffinLid.position = coffinPos + glm::vec3(-0.35f, 0.453f, 0.0f) * coffinScale;
    coffinLid.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    coffinLid.scale = glm::vec3(coffinScale);
    coffinLid.interactive = true;
    coffinLid.animType = ANIM_ROTATE;
    coffinLid.animTarget = glm::vec3(0.0f, -110.0f, 0.0f);
    coffinLid.range = 3.0f;
    coffinLid.maxAngle = 35.0f;
    coffinLid.viewCamPos = coffinPos + glm::vec3(2.2f, 2.7f, 1.2f);
    coffinLid.viewCamTarget = coffinPos + glm::vec3(0.0f, 0.5f, -1.3f);
    coffinLid.horrorType = ANIM_TRANSLATE;
    coffinLid.horrorTarget = glm::vec3(0.0f, 0.06f, 0.0f);
    cemetery.objects.push_back(coffinLid);

    SceneObject tombstone;
    tombstone.name = "tombstone";
    tombstone.model = tryLoadModel("models/cemetery/tombstone/replacement/Tombstone_1.obj");
    tombstone.position = glm::vec3(4.0f, 0.0f, -3.0f);
    tombstone.scale = glm::vec3(0.5f);
    cemetery.objects.push_back(tombstone);

    SceneObject tree;
    tree.name = "dead_tree";
    tree.model = tryLoadModel("models/cemetery/dead_tree/dry_branches_medium_01_4k.fbx");
    tree.position = glm::vec3(-6.5f, 6.0f, -6.0f);
    tree.scale = glm::vec3(10.0f);
    cemetery.objects.push_back(tree);
}
