#pragma once
// Bonus sounds (M1): playSound() wrapper + background music toggled with M
// Cross-platform: Windows uses winmm, Linux no-op (install miniaudio for real audio)
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#ifdef _WIN32
    #define NOMINMAX
    #include <windows.h>
    #include <mmsystem.h>
    #pragma comment(lib, "winmm.lib")
#endif

inline bool musicPlaying = false;

// plays a sound file once asynchronously
inline void playSound(const char* file)
{
#ifdef _WIN32
    PlaySoundA(file, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#else
    (void)file;
#endif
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
#ifdef _WIN32
            mciSendStringA("open \"sounds/music.wav\" type waveaudio alias bgm", NULL, 0, NULL);
            mciSendStringA("play bgm repeat", NULL, 0, NULL);
#endif
            musicPlaying = true;
        }
        else
        {
#ifdef _WIN32
            mciSendStringA("stop bgm", NULL, 0, NULL);
            mciSendStringA("close bgm", NULL, 0, NULL);
#endif
            musicPlaying = false;
        }
    }
    mWasPressed = mPressed;
}