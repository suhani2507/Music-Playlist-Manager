#ifndef SONG_H
#define SONG_H

#include <string>

struct Song {
    std::string title;
    std::string artist;
    int duration;           // in seconds
    std::string filePath;   
};

#endif