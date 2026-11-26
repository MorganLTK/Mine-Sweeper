#pragma once
#include "Interfaces.hpp"
#include "MenuModel.hpp"

class MenuView : public View {

public:
    void draw(GameModel& model) override;

    void drawMainMenu(MenuModel model);

    void drawDifficultySelectMenu(MenuModel model) ;

    void drawPauseMenu(MenuModel model) ;

    void drawGameOverMenu(MenuModel model);

    //Window width in pixels, available before view construction.
    static int windowW();

    //Window height in pixels, available before view construction.
    static int windowH();

private:


};