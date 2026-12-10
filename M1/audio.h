#pragma once
// Bonus sounds (M1): background music, footsteps, scene switch, camera shutter, scream.
// Uses Windows MCI (mciSendString) with .wav files (MP3 failed to open on our PCs), and several sounds can play at the
// same time because each one is opened under its own short name (alias).
// On Linux every function does nothing, so the project still builds there.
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

// sends one MCI command, e.g. "play bgm"; prints the reason to the console if it fails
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

// opens a sound file once under a short name; does nothing if the file is missing
inline void openSound(const char* file, const char* alias)
{
#ifdef _WIN32
    char fullPath[MAX_PATH];
    GetFullPathNameA(file, MAX_PATH, fullPath, NULL);            // MCI needs the full path
    if (GetFileAttributesA(fullPath) == INVALID_FILE_ATTRIBUTES)
    {
        std::cout << "[audio] file not found: " << fullPath << std::endl;
        return;
    }
    // try the MP3 player first; if Windows refuses it, let Windows pick the player from the file type
    if (!mci(std::string("open \"") + fullPath + "\" type mpegvideo alias " + alias))
        mci(std::string("open \"") + fullPath + "\" alias " + alias);
#else
    (void)file; (void)alias;
#endif
}

// opens every sound and starts the background music (call once, after the window is created)
inline void initAudio()
{
    openSound("sounds/background.wav",     "bgm");
    openSound("sounds/footsteps.wav",      "steps");
    openSound("sounds/scene.wav",          "scene");
    openSound("sounds/camera_shutter.wav", "shutter");
    openSound("sounds/scream.wav",         "scream");
    mci("play bgm repeat");                                       // loops for the whole run
    musicPlaying = true;
}

// plays an opened sound from the beginning (it can overlap with other sounds)
inline void playSfx(const char* alias)
{
    mci(std::string("seek ") + alias + " to start");
    mci(std::string("play ") + alias);
}

// footsteps loop while the player walks and stop when the player stands still
inline void setFootsteps(bool walking)
{
    static bool stepsOn = false;
    if (walking == stepsOn) return;                               // only send a command when it changes
    stepsOn = walking;
    if (walking) mci("play steps repeat");
    else         mci("pause steps");
}

// closes every sound (call once before the program ends)
inline void closeAudio()
{
    mci("close all");
}

// plays a .wav file once (kept for older calls such as boundary.wav / light.wav)
inline void playSound(const char* file)
{
#ifdef _WIN32
    PlaySoundA(file, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#else
    (void)file;
#endif
}

// M pauses / resumes the background music (once per press)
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
