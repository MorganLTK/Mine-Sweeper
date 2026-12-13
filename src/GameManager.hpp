#pragma once
#include "raylib.h"
#include "BoardModel.hpp"
#include "DefaultView.hpp"
#include "BoardController.hpp"
#include "MenuModel.hpp"
#include "MenuView.hpp"
#include "MenuController.hpp"
#include "Interfaces.hpp"
#include "AudioManager.hpp"

enum class GameScreen {
    MAIN_MENU,
    DIFFICULTY_SELECT,
    GAME,
    PAUSE_MENU,
    GAME_OVER
};

class GameManager {
public:
    GameManager() = default;
    
    void initialize();
    void update();
    void draw();
	void setMenuButtonActions();
    void shutdown() { audio.unload(); }

    GameScreen getCurrentScreen() { return currentScreen; }
    bool getShouldExit() { return shouldExit; }
    bool isGameOver() { return boardModel.gameState == BoardModel::GameState::LOST || boardModel.gameState == BoardModel::GameState::WON; };

private:

    bool shouldExit = false;
    AudioManager audio;
    MenuController menuController{this};
    GameScreen currentScreen;
    BoardModel boardModel;
    MenuModel menuModel;
    BoardController boardController;
    DefaultView boardView;
    MenuView menuView;
 
};