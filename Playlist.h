#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include "Song.h"

// Doubly circular linked list.
class Playlist {
private:
    struct Node {
        Song song;
        Node* next;
        Node* prev;
        Node(const Song& s) : song(s), next(nullptr), prev(nullptr) {}
    };

    Node* head;      // first song
    Node* tail;      // last song
    Node* current;   // song now selected / playing
    int   count;

    Node* findNode(const std::string& title) const;

public:
    Playlist();
    ~Playlist();
    Playlist(const Playlist&) = delete;             // delete copies
    Playlist& operator=(const Playlist&) = delete;

    // insertion / deletion
    void addAtEnd(const Song& s);
    void addAtBeginning(const Song& s);
    bool removeSong(const std::string& title);
    void clear();

    // navigation 
    void playNext();
    void playPrevious();
    bool playSong(const std::string& title);
    void showCurrent() const;
    bool getCurrent(Song& out) const;              

    // utilities
    void display() const;
    bool search(const std::string& title) const;
    void shuffle();

    // file handling
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

    bool isEmpty() const { return count == 0; }
    int  size() const    { return count; }
};

#endif
