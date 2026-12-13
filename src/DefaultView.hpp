#pragma once
#include "raylib.h"
#include "Interfaces.hpp"
#include "BoardModel.hpp"

class DefaultView : public View {
public:
    

    //Render current model
    void draw(GameModel& model) override;

    //Window width in pixels, available before view construction.
    static int windowW();

    //Window height in pixels, available before view construction.
    static int windowH();

    void setFont(Font font) { customFont = font; }
private:
    Font customFont{};
    Color cellColor = { 197, 0, 60, 255 };
    Color flagColor = { 243, 230, 0, 255 };
    Color unsureColor = { 85, 234, 212, 255 };
    Color numberColor = { 0,184,255, 255 };
};