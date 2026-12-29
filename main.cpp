#include <iostream>
#include <fstream>
#include <string>
#include "Playlist.h"
#include "AudioPlayer.h"

using namespace std;

static const string SAVE_FILE = "playlist.txt";
static bool audioActive = false;     // true once something has been started and not stopped

// ---------- input helpers ----------
int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        try { return stoi(line); }
        catch (...) { cout << "Please enter a valid number.\n"; }
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// Dragging a file into the terminal adds quotes around the path; remove them.
string stripQuotes(string s) {
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"')
        s = s.substr(1, s.size() - 2);
    return s;
}

// '|' separates fields in the save file, so it must not appear in titles/artists.
string sanitize(string s) {
    for (char& c : s) if (c == '|') c = '-';
    return s;
}

bool fileExists(const string& path) {
    ifstream f(path);
    return f.good();
}

// ---------- audio glue ----------
void playCurrent(Playlist& playlist) {
    Song s;
    if (!playlist.getCurrent(s)) return;
    if (s.filePath.empty()) {
        cout << "(this song has no audio file)\n";
        AudioPlayer::stop();
        audioActive = false;
        return;
    }
    if (AudioPlayer::play(s.filePath)) {
        audioActive = true;
    } else {
        cout << "Could not play: " << s.filePath << "\n"
             << "Check that the path is correct and the file is an mp3 or wav.\n";
        audioActive = false;
    }
}

// ---------- adding songs ----------
void addSong(Playlist& playlist, bool atEnd) {
    Song s;
    s.title = sanitize(readLine("Title: "));
    if (s.title.empty()) { cout << "Title cannot be empty.\n"; return; }
    s.artist   = sanitize(readLine("Artist: "));
    s.filePath = stripQuotes(readLine("Audio file path (press Enter to skip): "));

    if (!s.filePath.empty() && !fileExists(s.filePath))
        cout << "Warning: no file found at that path. The song will still be added.\n";

    s.duration = readInt("Duration in seconds (0 = auto-detect): ");
    if (s.duration <= 0) {
        s.duration = 0;
        if (!s.filePath.empty()) {
            int d = AudioPlayer::getDurationSeconds(s.filePath);
            if (d > 0) { s.duration = d; cout << "Detected duration: " << d << " seconds.\n"; }
            else cout << "Could not detect duration, set to 0.\n";
        }
    }

    if (atEnd) playlist.addAtEnd(s);
    else       playlist.addAtBeginning(s);
    cout << "Song added.\n";
}

// ---------- menu ----------
void showMenu() {
    cout << "\n***** MUSIC PLAYLIST PLAYER *****\n"
         << " 1. Add song at end\n"
         << " 2. Add song at beginning\n"
         << " 3. Remove song\n"
         << " 4. Show playlist\n"
         << " 5. Play current song\n"
         << " 6. Next song\n"
         << " 7. Previous song\n"
         << " 8. Play a specific song\n"
         << " 9. Search song\n"
         << "10. Shuffle playlist\n"
         << "11. Pause\n"
         << "12. Resume\n"
         << "13. Stop\n"
         << "14. Save playlist\n"
         << "15. Load playlist\n"
         << " 0. Exit\n";
}

int main() {
    Playlist playlist;

    if (playlist.loadFromFile(SAVE_FILE))
        cout << "Loaded " << playlist.size() << " songs from " << SAVE_FILE << ".\n";

    int choice;
    do {
        showMenu();
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addSong(playlist, true);  break;
            case 2: addSong(playlist, false); break;

            case 3: {
                string title = readLine("Title to remove: ");
                Song before, after;
                bool hadCurrent = playlist.getCurrent(before);
                if (playlist.removeSong(title)) {
                    cout << "Song removed.\n";
                    bool hasCurrent = playlist.getCurrent(after);
                    bool currentChanged = hadCurrent &&
                        (!hasCurrent || after.title != before.title || after.filePath != before.filePath);
                    if (currentChanged && audioActive) {       // the playing song was deleted
                        if (hasCurrent) { playlist.showCurrent(); playCurrent(playlist); }
                        else { AudioPlayer::stop(); audioActive = false; }
                    }
                } else cout << "Song not found.\n";
                break;
            }

            case 4: playlist.display(); break;

            case 5:
                playlist.showCurrent();
                playCurrent(playlist);
                break;

            case 6: playlist.playNext();     playCurrent(playlist); break;
            case 7: playlist.playPrevious(); playCurrent(playlist); break;

            case 8:
                if (playlist.playSong(readLine("Title to play: "))) playCurrent(playlist);
                else cout << "Song not found.\n";
                break;

            case 9:
                if (!playlist.search(readLine("Title to search: "))) cout << "Song not found.\n";
                break;

            case 10:
                playlist.shuffle();
                AudioPlayer::stop();
                audioActive = false;
                cout << "Playlist shuffled. Choose 5 to start playing from the top.\n";
                break;

            case 11: AudioPlayer::pause();  break;
            case 12: AudioPlayer::resume(); break;
            case 13: AudioPlayer::stop(); audioActive = false; break;

            case 14:
                cout << (playlist.saveToFile(SAVE_FILE) ? "Saved.\n" : "Could not save file.\n");
                break;
            case 15:
                AudioPlayer::stop();
                audioActive = false;
                cout << (playlist.loadFromFile(SAVE_FILE) ? "Loaded.\n" : "No saved file found.\n");
                break;

            case 0:
                AudioPlayer::stop();
                playlist.saveToFile(SAVE_FILE);
                cout << "Playlist saved. Goodbye!\n";
                break;

            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}