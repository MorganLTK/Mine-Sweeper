#include "AudioManager.hpp"

// Loads audio resources for the game and starts playing the background ambience, setting the volume for music.
void AudioManager::load() {
    reveal = LoadSound("resources/reveal.wav");
    flag = LoadSound("resources/flag.wav");
    explosion = LoadSound("resources/explosion.wav");
    win = LoadSound("resources/win.wav");

    music = LoadMusicStream("resources/music.mp3");   
    SetMusicVolume(music, 0.4f);                     
    PlayMusicStream(music);
}

//Unloading each audio resource.
void AudioManager::unload() {
    UnloadSound(reveal);
    UnloadSound(flag);
    UnloadSound(explosion);
    UnloadSound(win);
    UnloadMusicStream(music);
}

//Update the music stream for continuous playback.
void AudioManager::update() {
    UpdateMusicStream(music);
}