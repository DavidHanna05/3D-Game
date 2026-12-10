#pragma once
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "model.h"
#include "shader.h"

enum AnimType { ANIM_NONE, ANIM_TRANSLATE, ANIM_ROTATE, ANIM_SPIN, ANIM_SCALE, ANIM_COLOR };

struct SceneObject {
    std::string name;
    Model* model = nullptr;

    // base transform (initial state)
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);   // degrees around x, y, z
    glm::vec3 scale    = glm::vec3(1.0f);

    // current animation state (added on top of the base; reset to these defaults)
    glm::vec3 animOffset   = glm::vec3(0.0f);
    glm::vec3 animRotation = glm::vec3(0.0f);
    float     animScale    = 1.0f;
    glm::vec3 tint         = glm::vec3(1.0f); // multiplied with the texture color in model.frag

    // interaction data (filled by the owner in objects_mX.h)
    bool      interactive = false;
    AnimType  animType    = ANIM_NONE;
    glm::vec3 animTarget  = glm::vec3(0.0f); // offset / rotation degrees / spin axis / color
    float     animTargetScale = 1.0f;        // for ANIM_SCALE
    glm::vec3 animGlow    = glm::vec3(1.0f); // optional tint faded in alongside any animType (1,1,1 = off)
    float     range       = 3.0f;            // max distance to interact
    float     maxAngle    = 35.0f;           // max degrees between player facing and object
    glm::vec3 viewCamPos    = glm::vec3(0.0f); // camera position during the interaction
    glm::vec3 viewCamTarget = glm::vec3(0.0f); // point the camera looks at

    // horror idle animation (used by M4 when horrorOn)
    AnimType  horrorType   = ANIM_NONE;
    glm::vec3 horrorTarget = glm::vec3(0.0f);
};

struct Scene {
    std::string name;
    std::vector<SceneObject> objects;
    Model* ground = nullptr;
    glm::vec2 minXZ, maxXZ;       // boundaries for the player
    glm::vec3 spawnPos;           // where the player starts in this scene
};

extern Scene scenes[2];

// builds the model matrix: base transform, then animation on top
inline glm::mat4 getModelMatrix(const SceneObject& o)
{
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, o.position + o.animOffset);
    glm::vec3 rot = o.rotation + o.animRotation;
    model = glm::rotate(model, glm::radians(rot.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rot.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rot.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::scale(model, o.scale * o.animScale);
    return model;
}

// draws ground + all objects of scenes[currentScene] with the given shader (sets "model" and "tint")
inline void drawScene(Shader& shader)
{
    Scene& s = scenes[currentScene];
    if (s.ground != nullptr)
    {
        shader.setVec3("tint", glm::vec3(1.0f));
        float tileSize = 3.0f;
        for (float x = s.minXZ.x; x <= s.maxXZ.x; x += tileSize)
        {
            for (float z = s.minXZ.y; z <= s.maxXZ.y; z += tileSize)
            {
                glm::mat4 groundModel = glm::mat4(1.0f);
                groundModel = glm::translate(groundModel, glm::vec3(x, -0.02f, z));
                groundModel = glm::scale(groundModel, glm::vec3(tileSize, 0.05f, tileSize));
                shader.setMat4("model", groundModel);
                s.ground->Draw(shader);
            }
        }
    }
    for (const SceneObject& o : s.objects)
    {
        if (o.model == nullptr) continue;
        shader.setMat4("model", getModelMatrix(o));
        shader.setVec3("tint", o.tint);
        o.model->Draw(shader);
    }
}

// resets every animation field of an object to its default value
inline void resetObject(SceneObject& o)
{
    o.animOffset = glm::vec3(0.0f);
    o.animRotation = glm::vec3(0.0f);
    o.animScale = 1.0f;
    o.tint = glm::vec3(1.0f);
}

