#pragma once
#include "Interfaces.hpp"
#include "MenuModel.hpp"
#include "BoardLayout.hpp"

class MenuView : public View {

public:
	//Override the draw method from the View interface to render the menu model on the screen.
    void draw(GameModel& model) override;

	//draw methods for different menu screens, including the title and buttons, using the provided MenuModel.
    void drawMainMenu(MenuModel model);
    void drawDifficultySelectMenu(MenuModel model);
    void drawPauseMenu(MenuModel model) ;
    void drawGameLostMenu(MenuModel model);
    void drawGameWonMenu(MenuModel model);

	// Returns the custom font used for rendering text in the menu view.
	Font getCustomFont() { return customFont; }

    //Window width in pixels, available before view construction.
    static int windowW();

    //Window height in pixels, available before view construction.
    static int windowH();

	//loads a custom font for rendering text in the menu view.
    void loadCustomFont();

	//unloads the custom font
    void unloadCustomFont();

private:
	// Custom font used for rendering text in the menu view.
    Font customFont;
	// Color used for the title text in the menu view.
    Color titleColour = { 85, 234, 212, 255 };
};