#pragma once
// Bonus sounds (M1): playSound() wrapper + background music toggled with M
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

inline bool musicPlaying = false;

// plays a sound file once asynchronously
inline void playSound(const char* file)
{
    PlaySoundA(file, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
}

// toggles background music loop with M (once per press)
inline void handleAudioKey(GLFWwindow* window)
{
    static bool mWasPressed = false;
    bool mPressed = glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS;
    if (mPressed && !mWasPressed)
    {
        if (!musicPlaying)
        {
            mciSendStringA("open \"sounds/music.wav\" type waveaudio alias bgm", NULL, 0, NULL);
            mciSendStringA("play bgm repeat", NULL, 0, NULL);
            musicPlaying = true;
        }
        else
        {
            mciSendStringA("stop bgm", NULL, 0, NULL);
            mciSendStringA("close bgm", NULL, 0, NULL);
            musicPlaying = false;
        }
    }
    mWasPressed = mPressed;
}
