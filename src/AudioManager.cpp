#include "AudioManager.hpp"


void AudioManager::load() {
    reveal = LoadSound("resources/reveal.wav");
    flag = LoadSound("resources/flag.wav");
    explosion = LoadSound("resources/explosion.wav");
    win = LoadSound("resources/win.wav");

    music = LoadMusicStream("resources/music.mp3");   
    SetMusicVolume(music, 0.4f);                     
    PlayMusicStream(music);
}

void AudioManager::unload() {
    UnloadSound(reveal);
    UnloadSound(flag);
    UnloadSound(explosion);
    UnloadSound(win);
    UnloadMusicStream(music);
}

void AudioManager::update() {
    UpdateMusicStream(music);
}