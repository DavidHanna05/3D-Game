#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <iostream>

#ifdef _WIN32
    #define NOMINMAX
    #include <windows.h>
    #include <mmsystem.h>
    #pragma comment(lib, "winmm.lib")
#endif

inline bool musicPlaying = false;

inline bool mci(const std::string& command)
{
#ifdef _WIN32
    MCIERROR err = mciSendStringA(command.c_str(), NULL, 0, NULL);
    if (err != 0)
    {
        char msg[256];
        mciGetErrorStringA(err, msg, sizeof(msg));
        std::cout << "[audio] \"" << command << "\" failed: " << msg << std::endl;
        return false;
    }
    return true;
#else
    (void)command;
    return true;
#endif
}

inline void openSound(const char* file, const char* alias)
{
#ifdef _WIN32
    char fullPath[MAX_PATH];
    GetFullPathNameA(file, MAX_PATH, fullPath, NULL);
    if (GetFileAttributesA(fullPath) == INVALID_FILE_ATTRIBUTES)
    {
        std::cout << "[audio] file not found: " << fullPath << std::endl;
        return;
    }

    if (!mci(std::string("open \"") + fullPath + "\" type mpegvideo alias " + alias))
        mci(std::string("open \"") + fullPath + "\" alias " + alias);
#else
    (void)file; (void)alias;
#endif
}

inline void initAudio()
{
    openSound("sounds/background.wav",     "bgm");
    openSound("sounds/footsteps.wav",      "steps");
    openSound("sounds/scene.wav",          "scene");
    openSound("sounds/camera_shutter.wav", "shutter");
    openSound("sounds/scream.wav",         "scream");
    mci("play bgm repeat");
    musicPlaying = true;
}

inline void playSfx(const char* alias)
{
    mci(std::string("seek ") + alias + " to start");
    mci(std::string("play ") + alias);
}

inline void setFootsteps(bool walking)
{
    static bool stepsOn = false;
    if (walking == stepsOn) return;
    stepsOn = walking;
    if (walking) mci("play steps repeat");
    else         mci("pause steps");
}

inline void closeAudio()
{
    mci("close all");
}

inline void playSound(const char* file)
{
#ifdef _WIN32
    PlaySoundA(file, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#else
    (void)file;
#endif
}

inline void handleAudioKey(GLFWwindow* window)
{
    static bool mWasPressed = false;
    bool mPressed = glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS;
    if (mPressed && !mWasPressed)
    {
        musicPlaying = !musicPlaying;
        if (musicPlaying) mci("resume bgm");
        else              mci("pause bgm");
    }
    mWasPressed = mPressed;
}
