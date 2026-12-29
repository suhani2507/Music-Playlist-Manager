#include "Playlist.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <random>
#include <cctype>

using namespace std;

// ---------- helpers ----------
static string toLower(string s) {
    for (char& c : s) c = tolower(static_cast<unsigned char>(c));
    return s;
}

static string formatTime(int seconds) {
    return to_string(seconds / 60) + ":" + (seconds % 60 < 10 ? "0" : "") + to_string(seconds % 60);
}

static vector<string> split(const string& line, char delim) {
    vector<string> parts;
    string item;
    stringstream ss(line);
    while (getline(ss, item, delim)) parts.push_back(item);
    return parts;
}

// ---------- constructor / destructor ----------
Playlist::Playlist() : head(nullptr), tail(nullptr), current(nullptr), count(0) {}

Playlist::~Playlist() { clear(); }

void Playlist::clear() {
    if (!head) return;
    tail->next = nullptr;          // break the circle so we can walk to the end
    Node* temp = head;
    while (temp) {
        Node* nxt = temp->next;
        delete temp;
        temp = nxt;
    }
    head = tail = current = nullptr;
    count = 0;
}

// ---------- find (private helper) ----------
Playlist::Node* Playlist::findNode(const string& title) const {
    if (!head) return nullptr;
    string key = toLower(title);
    Node* temp = head;
    do {
        if (toLower(temp->song.title) == key) return temp;
        temp = temp->next;
    } while (temp != head);        // circular: stop when we are back at the start
    return nullptr;
}

// ---------- insertion ----------
void Playlist::addAtEnd(const Song& s) {
    Node* n = new Node(s);
    if (!head) {                   // first song: points to itself both ways
        head = tail = current = n;
        n->next = n->prev = n;
    } else {
        n->prev = tail;
        n->next = head;
        tail->next = n;
        head->prev = n;
        tail = n;
    }
    count++;
}

void Playlist::addAtBeginning(const Song& s) {
    Node* n = new Node(s);
    if (!head) {
        head = tail = current = n;
        n->next = n->prev = n;
    } else {
        n->next = head;
        n->prev = tail;
        tail->next = n;
        head->prev = n;
        head = n;
    }
    count++;
}

// ---------- deletion ----------
bool Playlist::removeSong(const string& title) {
    Node* target = findNode(title);
    if (!target) return false;

    if (count == 1) {              // only song in the playlist
        delete target;
        head = tail = current = nullptr;
        count = 0;
        return true;
    }

    if (target == head)    head = target->next;
    if (target == tail)    tail = target->prev;
    if (target == current) current = target->next;   // move on if it was selected

    target->prev->next = target->next;               // re-link neighbours
    target->next->prev = target->prev;
    delete target;
    count--;
    return true;
}

// ---------- navigation ----------
void Playlist::showCurrent() const {
    if (!current) { cout << "Nothing is playing.\n"; return; }
    cout << "Now playing: " << current->song.title << " - " << current->song.artist
         << " [" << formatTime(current->song.duration) << "]\n";
}

bool Playlist::getCurrent(Song& out) const {
    if (!current) return false;
    out = current->song;
    return true;
}

void Playlist::playNext() {
    if (!current) { cout << "Playlist is empty.\n"; return; }
    current = current->next;
    showCurrent();
}

void Playlist::playPrevious() {
    if (!current) { cout << "Playlist is empty.\n"; return; }
    current = current->prev;
    showCurrent();
}

bool Playlist::playSong(const string& title) {
    Node* n = findNode(title);
    if (!n) return false;
    current = n;
    showCurrent();
    return true;
}

// ---------- utilities ----------
void Playlist::display() const {
    if (!head) { cout << "Playlist is empty.\n"; return; }
    cout << "\n  #  Title                     Artist               Time   Audio\n";
    cout << "  ------------------------------------------------------------\n";
    Node* temp = head;
    int i = 1;
    do {
        cout << (temp == current ? "> " : "  ")
             << setw(2) << left << i++ << " "
             << setw(25) << temp->song.title << " "
             << setw(20) << temp->song.artist << " "
             << setw(6)  << formatTime(temp->song.duration) << " "
             << (temp->song.filePath.empty() ? "no" : "yes") << "\n";
        temp = temp->next;
    } while (temp != head);
    cout << "  (" << count << " songs, '>' marks the current song)\n";
}

bool Playlist::search(const string& title) const {
    Node* n = findNode(title);
    if (!n) return false;
    cout << "Found: " << n->song.title << " - " << n->song.artist
         << " [" << formatTime(n->song.duration) << "]"
         << (n->song.filePath.empty() ? "" : "  file: " + n->song.filePath) << "\n";
    return true;
}

void Playlist::shuffle() {
    if (count < 2) return;
    vector<Song> songs;
    Node* temp = head;
    do { songs.push_back(temp->song); temp = temp->next; } while (temp != head);

    random_device rd;
    mt19937 gen(rd());
    std::shuffle(songs.begin(), songs.end(), gen);

    clear();
    for (const Song& s : songs) addAtEnd(s);
}

// ---------- file handling ----------
// Format: title|artist|duration|filePath   (one song per line)
bool Playlist::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) return false;
    if (head) {
        Node* temp = head;
        do {
            out << temp->song.title << "|" << temp->song.artist << "|"
                << temp->song.duration << "|" << temp->song.filePath << "\n";
            temp = temp->next;
        } while (temp != head);
    }
    return true;
}

bool Playlist::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) return false;
    clear();
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // Windows line endings
        vector<string> f = split(line, '|');
        if (f.size() < 3) continue;                                  // malformed line
        try {
            Song s{f[0], f[1], stoi(f[2]), f.size() > 3 ? f[3] : string()};
            addAtEnd(s);
        } catch (...) { /* bad duration, skip line */ }
    }
    return true;
}