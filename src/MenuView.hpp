#pragma once
#include "Interfaces.hpp"
#include "MenuModel.hpp"
#include "BoardLayout.hpp"

class MenuView : public View {

public:
    void draw(GameModel& model) override;

    void drawMainMenu(MenuModel model);

    void drawDifficultySelectMenu(MenuModel model) ;

    void drawPauseMenu(MenuModel model) ;

    void drawGameLostMenu(MenuModel model);
    void drawGameWonMenu(MenuModel model);
	Font getCustomFont() { return customFont; }

    //Window width in pixels, available before view construction.
    static int windowW();

    //Window height in pixels, available before view construction.
    static int windowH();

    void loadCustomFont();

    void unloadCustomFont();

private:
    Font customFont;
    Color titleColour = { 85, 234, 212, 255 };
};