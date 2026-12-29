#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include <string>

namespace AudioPlayer {
    bool play(const std::string& path);                 // stops current audio, starts this file
    void pause();
    void resume();
    void stop();
    int getDurationSeconds(const std::string& path);   // -1 if it cannot be detected
}

#endif