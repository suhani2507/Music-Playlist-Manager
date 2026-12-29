#include "AudioPlayer.h"
#include <iostream>
#include <cstdlib>

#ifdef _WIN32
// ===================== Windows implementation (MCI) =====================
#include <windows.h>
#include <mmsystem.h>

namespace AudioPlayer {

void stop() {
    mciSendStringA("stop song", NULL, 0, NULL);
    mciSendStringA("close song", NULL, 0, NULL);
}

bool play(const std::string& path) {
    stop();                                    // close whatever was playing
    if (path.empty()) return false;
    std::string cmd = "open \"" + path + "\" alias song";
    if (mciSendStringA(cmd.c_str(), NULL, 0, NULL) != 0) return false;
    return mciSendStringA("play song", NULL, 0, NULL) == 0;   // returns immediately
}

void pause()  { mciSendStringA("pause song",  NULL, 0, NULL); }
void resume() { mciSendStringA("resume song", NULL, 0, NULL); }

int getDurationSeconds(const std::string& path) {
    std::string cmd = "open \"" + path + "\" alias probe";
    if (mciSendStringA(cmd.c_str(), NULL, 0, NULL) != 0) return -1;
    mciSendStringA("set probe time format milliseconds", NULL, 0, NULL);
    char buf[64] = {0};
    int err = mciSendStringA("status probe length", buf, sizeof(buf), NULL);
    mciSendStringA("close probe", NULL, 0, NULL);
    if (err != 0) return -1;
    return std::atoi(buf) / 1000;
}

}

#else
// ===================== Fallback (non-Windows) =====================
namespace AudioPlayer {

void stop()   { std::cout << "[audio] stopped\n"; }
bool play(const std::string& path) {
    if (path.empty()) return false;
    std::cout << "[audio] would play: " << path << "\n";
    return true;
}
void pause()  { std::cout << "[audio] paused\n"; }
void resume() { std::cout << "[audio] resumed\n"; }
int  getDurationSeconds(const std::string&) { return -1; }

}
#endif