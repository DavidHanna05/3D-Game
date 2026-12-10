#pragma once
// M1 models in Scene A (Cemetery Grounds): iron gate, coffin lid (interactive), coffin body, tombstone, dead tree (static)
#include <fstream>
#include <functional>
#include "scene.h"
#include "player.h"

// loads a Model only if the file exists on disk, otherwise returns nullptr
inline Model* tryLoadModel(const char* path)
{
    std::ifstream f(path);
    if (!f.good()) return nullptr;
    return new Model(path);
}

// gives every mesh without a texture a 1x1 texture in its material color (Kd from the .mtl),
// so color-only models (like the gravekeeper) are not drawn black by the textured shader
inline void addColorTextures(Model* model, const char* path)
{
    if (model == nullptr) return;

    // read the file again with the same flags as model.h, so the meshes come in the same order
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);
    if (!scene || !scene->mRootNode) return;

    // collect each mesh's material color, walking the nodes the same way as Model::processNode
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
    if (colors.size() != model->meshes.size()) return;   // different order: leave the model as it is

    for (size_t i = 0; i < model->meshes.size(); i++)
    {
        Mesh& mesh = model->meshes[i];
        if (!mesh.textures.empty()) continue;            // already has a real texture

        unsigned char pixel[3] = {
            (unsigned char)(colors[i].r * 255.0f),
            (unsigned char)(colors[i].g * 255.0f),
            (unsigned char)(colors[i].b * 255.0f) };

        Texture tex;
        glGenTextures(1, &tex.id);
        glBindTexture(GL_TEXTURE_2D, tex.id);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);           // rows of 3 bytes are not 4-byte aligned
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, pixel);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        tex.type = "texture_diffuse";
        tex.path = "color";
        mesh.textures.push_back(tex);
    }
}

// the gate has two doors (two objects); E only animates the nearest one,
// so every frame the other door copies its movement, mirrored, and both open together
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

    // whichever door the interaction / horror code moved this frame leads, the other one follows
    static glm::vec3 lastLeft(0.0f), lastRight(0.0f);
    if (left->animRotation != lastLeft)        right->animRotation = -left->animRotation;
    else if (right->animRotation != lastRight) left->animRotation  = -right->animRotation;
    lastLeft = left->animRotation;
    lastRight = right->animRotation;
}

// adds the iron gate, coffin, tombstone, dead tree, player model and both grounds
inline void addObjectsM1(Scene& cemetery)
{
    cemetery.name = "Cemetery Grounds";
    cemetery.minXZ = glm::vec2(-9.0f, -9.0f);     // smaller area (was 30 x 30) so the objects fill it
    cemetery.maxXZ = glm::vec2(9.0f, 9.0f);
    cemetery.spawnPos = glm::vec3(0.0f, 0.0f, 7.0f);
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
    gate.position = glm::vec3(-2.1f, 0.0f, 8.5f);   // entrance at the front edge
    gate.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    gate.scale = glm::vec3(0.002f);
    gate.interactive = true;
    gate.animType = ANIM_ROTATE;
    gate.animTarget = glm::vec3(0.0f, 0.0f, -100.0f);
    gate.range = 4.5f;      // measured to the hinge post, not the middle of the gate
    gate.maxAngle = 60.0f;  // wide, so facing the middle of the gate still counts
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

    // 2. Coffin: lies on the ground in front of the tombstone, head towards the stone, feet towards +z.
    // rotation.x = -90 lays the standing model on its back, so the lid side faces up.
    // The tombstone model is off-centre: its visible centre is at about (-1.6, 0, -3).
    const float coffinScale = 1.3f;                         // model is 1.95 long, so about 2.5 long
    glm::vec3 coffinPos = glm::vec3(-1.6f, 0.0f, 0.1f);     // the coffin's foot end; it extends 1.95 * scale towards -z

    SceneObject coffin;
    coffin.name = "coffin";
    coffin.model = tryLoadModel("models/cemetery/coffin/coffin.obj");
    coffin.position = coffinPos;
    coffin.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    coffin.scale = glm::vec3(coffinScale);
    cemetery.objects.push_back(coffin);

    // the lid's origin is on its hinge; lying down, the hinge moves to (-0.35, 0.453, 0) from the coffin's position.
    // animRotation.y turns it around the hinge before the -90 x rotation lays it down, so it opens upwards.
    SceneObject coffinLid;
    coffinLid.name = "coffin lid";
    coffinLid.model = tryLoadModel("models/cemetery/coffin/coffin_lid.obj");
    coffinLid.position = coffinPos + glm::vec3(-0.35f, 0.453f, 0.0f) * coffinScale; // hinge point (left edge), scaled too
    coffinLid.rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    coffinLid.scale = glm::vec3(coffinScale);
    coffinLid.interactive = true;
    coffinLid.animType = ANIM_ROTATE;
    coffinLid.animTarget = glm::vec3(0.0f, -110.0f, 0.0f);            // swings open 110 degrees, upwards
    coffinLid.range = 3.0f;
    coffinLid.maxAngle = 35.0f;
    coffinLid.viewCamPos = coffinPos + glm::vec3(2.2f, 2.7f, 1.2f);    // above the feet, to the right
    coffinLid.viewCamTarget = coffinPos + glm::vec3(0.0f, 0.5f, -1.3f); // middle of the coffin
    coffinLid.horrorType = ANIM_TRANSLATE;                            // horror: lid knocks up and down
    coffinLid.horrorTarget = glm::vec3(0.0f, 0.06f, 0.0f);
    cemetery.objects.push_back(coffinLid);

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
    tree.position = glm::vec3(-6.5f, 6.0f, -6.0f);
    tree.scale = glm::vec3(10.0f);
    cemetery.objects.push_back(tree);
}
