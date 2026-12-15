#pragma once
#include "raylib.h"
#include "BoardModel.hpp"
#include "BoardView.hpp"
#include "BoardController.hpp"
#include "MenuModel.hpp"
#include "MenuView.hpp"
#include "MenuController.hpp"
#include "Interfaces.hpp"
#include "AudioManager.hpp"

// Enum class representing the different screens in the game.
enum class GameScreen {
    MAIN_MENU,
    DIFFICULTY_SELECT,
    GAME,
    PAUSE_MENU,
    GAME_OVER
};

class GameManager {
public:
    
	//initializes variables inside the game manager, loads audio and font, sets up button actions for the menu controller, and sets the initial screen to MAIN_MENU.
    void initialize();

	//update loop for detecting input and updating the game state based on the current screen.
    void update();

	//draw loop for rendering the current screen based on the game state.
    void draw();

	// Gives the buttons in the menu controller actions to perform when clicked.
	void setMenuButtonActions();

	// Unloads audio resources and performs any necessary cleanup before exiting the game.
    void shutdown() { audio.unload(); }

	// Returns the current screen being displayed in the game.
    GameScreen getCurrentScreen() { return currentScreen; }

	// Returns shouldExit, which indicates whether the game should exit or not.
    bool getShouldExit() { return shouldExit; }
    
	// Returns true if the game is over (either won or lost), false otherwise.
    bool isGameOver() { return boardModel.gameState == BoardModel::GameState::LOST || boardModel.gameState == BoardModel::GameState::WON; };

private:

    GameScreen currentScreen;
	// Flag indicating whether the game should exit.
    bool shouldExit = false;

	// AudioManager instance for managing audio playback and resources.
    AudioManager audio;

	// Instances of the menu model, board model, and their respective controllers and views.
    MenuModel menuModel;
    MenuView menuView;
    MenuController menuController{ this };

    BoardModel boardModel;
    BoardView boardView;
    BoardController boardController;
    
    
 
};