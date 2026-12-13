#pragma once
#include "raylib.h"


class AudioManager {
public:
    void load();
    void unload();
    void update();   

    void playReveal() { PlaySound(reveal); }
    void playFlag() { PlaySound(flag); }
    void playExplosion() { PlaySound(explosion); }
    void playWin() { PlaySound(win); }

private:
    Sound reveal{};
    Sound flag{};
    Sound explosion{};
    Sound win{};
    Music music{};
};