#pragma once
#include "raylib.h"
#include "Interfaces.hpp"

class DefaultView : public View {
public:
    

    //Render current model
    void draw(const BoardModel& model) override;

    //Window width in pixels, available before view construction.
    static int windowW();

    //Window height in pixels, available before view construction.
    static int windowH();
};