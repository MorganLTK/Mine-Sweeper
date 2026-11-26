#pragma once
#include "raylib.h"
#include "BoardModel.hpp"
#include "DefaultView.hpp"
#include "RaylibController.hpp"
#include "MenuModel.hpp"

enum class GameScreen {
    MAIN_MENU,
    DIFFICULTY_SELECT,
    GAME,
    PAUSE_MENU,
    GAME_OVER
};

class GameManager {
public:
    void update();
    void draw();
	void setMenuButtonActions();

private:
    GameScreen currentScreen;

    BoardModel model;
    RaylibController controller;
    DefaultView boardView;
	MenuModel menuModel;
};