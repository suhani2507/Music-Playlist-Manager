# Music Playlist Manager

A console music player in C++ built for my Data Structures course. The playlist is a doubly circular linked list, and each song points to a real audio file (mp3 or wav) that the program plays.

I chose this structure because a playlist loops: after the last song you go back to the first, and you can move in both directions. In this list the last node links to the first, so next and previous take constant time and adding or removing a song only changes a few pointers.

## Features

- Add a song by entering the path to its audio file
- Play the current song
- Go to the next or previous song
- Show and delete songs
- Playlist is saved in `playlist.txt` and loaded on the next run

## Files

```
main.cpp             menu and entry point
Playlist.h/.cpp      linked list and its operations
Song.h               song node
AudioPlayer.h/.cpp   audio playback
playlist.txt         saved playlist
songs/               audio files
```

## Build and run

Needs g++ (MinGW) on Windows, since playback uses Windows audio functions.

```
git clone https://github.com/suhani2507/Music-Playlist-Manager.git
cd Music-Playlist-Manager
g++ main.cpp Playlist.cpp AudioPlayer.cpp -o playlist
playlist
```

If you get linker errors about audio functions, add `-lwinmm` to the g++ command.

To add your own songs, put the file in the `songs` folder and enter a relative path like `songs/mysong.mp3` in the menu.

## Future ideas

Shuffle, search by title using a hash map, and a graphical interface.
