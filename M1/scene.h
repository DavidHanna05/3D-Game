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

    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale    = glm::vec3(1.0f);

    glm::vec3 animOffset   = glm::vec3(0.0f);
    glm::vec3 animRotation = glm::vec3(0.0f);
    float     animScale    = 1.0f;
    glm::vec3 tint         = glm::vec3(1.0f);

    bool      interactive = false;
    AnimType  animType    = ANIM_NONE;
    glm::vec3 animTarget  = glm::vec3(0.0f);
    float     animTargetScale = 1.0f;
    glm::vec3 animGlow    = glm::vec3(1.0f);
    float     range       = 3.0f;
    float     maxAngle    = 35.0f;
    glm::vec3 viewCamPos    = glm::vec3(0.0f);
    glm::vec3 viewCamTarget = glm::vec3(0.0f);

    AnimType  horrorType   = ANIM_NONE;
    glm::vec3 horrorTarget = glm::vec3(0.0f);
};

struct Scene {
    std::string name;
    std::vector<SceneObject> objects;
    Model* ground = nullptr;
    glm::vec2 minXZ, maxXZ;
    glm::vec3 spawnPos;
};

extern Scene scenes[2];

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

inline void resetObject(SceneObject& o)
{
    o.animOffset = glm::vec3(0.0f);
    o.animRotation = glm::vec3(0.0f);
    o.animScale = 1.0f;
    o.tint = glm::vec3(1.0f);
}
