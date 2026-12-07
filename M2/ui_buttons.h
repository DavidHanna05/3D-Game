#pragma once
// 4 on-screen buttons: Top, Front, Side, Perspective (M2)
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include "globals.h"
#include "shader.h"
#include "camera_control.h" // activeBtn + setViewMode (the buttons do the same as keys 1-4)
// stbi_load comes from stb_image.h, already included (implementation defined) in model.h

static Shader* uiShader = nullptr;     // shaders/ui.vert + ui.frag
static unsigned int btnVAO = 0;
static unsigned int btnTex[4] = {0};   // Top, Front, Side, Perspective

// button rects in units of the window HEIGHT (top-left origin), so they stay square on any window
static const float BTN_SIZE = 0.14f;
static const float BTN_X = 0.02f;
static const float BTN_Y[4] = {0.02f, 0.18f, 0.34f, 0.50f};

// loads one button image into a texture (1x1 white fallback if the file is missing)
static unsigned int loadButtonTexture(const char* path)
{
    unsigned int tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    int w, h, ch;
    unsigned char* data = stbi_load(path, &w, &h, &ch, 4);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
    else
    {
        std::cout << "Button texture failed to load: " << path << std::endl;
        unsigned char white[4] = {255, 255, 255, 255};
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
    }
    return tex;
}

// loads shaders/ui.vert + ui.frag, the quad and the 4 textures from textures/ui/
void initButtons()
{
    uiShader = new Shader("shaders/ui.vert", "shaders/ui.frag");

    // one unit quad (0..1) with matching UVs, moved/scaled into place per button when drawing
    float verts[] = { // pos       uv
        0.0f, 0.0f,   0.0f, 0.0f,
        1.0f, 0.0f,   1.0f, 0.0f,
        1.0f, 1.0f,   1.0f, 1.0f,
        0.0f, 1.0f,   0.0f, 1.0f };
    unsigned int idx[] = {0, 1, 2, 2, 3, 0};
    unsigned int vbo, ebo;
    glGenVertexArrays(1, &btnVAO);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    glBindVertexArray(btnVAO);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0); // position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1); // texture coordinates
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glBindVertexArray(0);

    btnTex[0] = loadButtonTexture("textures/ui/btn_top.jpeg");
    btnTex[1] = loadButtonTexture("textures/ui/btn_front.jpeg");
    btnTex[2] = loadButtonTexture("textures/ui/btn_side.jpeg");
    btnTex[3] = loadButtonTexture("textures/ui/btn_persp.jpeg");
}

// draws the 4 buttons (orthographic projection, depth test off), active one highlighted
void drawButtons()
{
    if (!uiShader) return;
    int w, h;
    glfwGetWindowSize(glfwGetCurrentContext(), &w, &h);
    float aspect = (h != 0) ? (float)w / (float)h : 1.0f;

    glDisable(GL_DEPTH_TEST);
    uiShader->use();
    // ortho over the window in height units, y down (same space as handleButtonClick)
    uiShader->setMat4("projection", glm::ortho(0.0f, aspect, 1.0f, 0.0f));
    uiShader->setInt("buttonTex", 0);

    glBindVertexArray(btnVAO);
    glActiveTexture(GL_TEXTURE0);
    for (int i = 0; i < 4; i++)
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(BTN_X, BTN_Y[i], 0.0f));
        model = glm::scale(model, glm::vec3(BTN_SIZE, BTN_SIZE, 1.0f));
        uiShader->setMat4("model", model);
        uiShader->setBool("isActive", i == activeBtn);
        glBindTexture(GL_TEXTURE_2D, btnTex[i]);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
}

// mouse click at window position (x, y): same as keys 1-4 when inside a button
void handleButtonClick(double x, double y, int w, int h)
{
    if (inInteraction) return; // view switching is blocked during an interaction
    if (h == 0) return;
    float mx = (float)x / (float)h; // height units, same space as the button rects
    float my = (float)y / (float)h;
    for (int i = 0; i < 4; i++)
    {
        if (mx >= BTN_X && mx <= BTN_X + BTN_SIZE &&
            my >= BTN_Y[i] && my <= BTN_Y[i] + BTN_SIZE)
        {
            activeBtn = i;
            setViewMode(i);
            // playSound("sounds/view.wav"); // bonus click sound (M1's audio.h)
            break;
        }
    }
}