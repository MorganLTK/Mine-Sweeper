#pragma once
#include "raylib.h"
#include "BoardModel.hpp"
#include "DefaultView.hpp"
#include "BoardController.hpp"
#include "MenuModel.hpp"
#include "MenuView.hpp"
#include "Interfaces.hpp"

enum class GameScreen {
    MAIN_MENU,
    DIFFICULTY_SELECT,
    GAME,
    PAUSE_MENU,
    GAME_OVER
};

class GameManager {
public:
    void initialize();
	

    void update();
    void draw();
	void setMenuButtonActions();

    GameScreen currentScreen;
    BoardModel boardModel;
    MenuModel menuModel;
    BoardController controller;
    DefaultView boardView;
    MenuView menuView;

private:
   
   
	
};