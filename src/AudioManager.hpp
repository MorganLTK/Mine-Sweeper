#pragma once
#include "raylib.h"


class AudioManager {
public:
	// Loads audio resources for the game and starts playing the background ambience.
    void load();
	// Unloads audio resources for the game.
    void unload();
	// Updates the audio manager, handling ambience playback.
    void update();   

    //Individual methods for each sound effect.
    void playReveal() { PlaySound(reveal); }
    void playFlag() { PlaySound(flag); }
    void playExplosion() { PlaySound(explosion); }
    void playWin() { PlaySound(win); }

private:
	//Individual sound effects and music stream for the game
    Sound reveal{};
    Sound flag{};
    Sound explosion{};
    Sound win{};
    Music music{};
};