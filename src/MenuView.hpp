#pragma once
#include "Interfaces.hpp"
class MenuView : public View {
    void draw(const BoardModel& model) override;

    //Window width in pixels, available before view construction.
    static int windowW();

    //Window height in pixels, available before view construction.
    static int windowH();
};