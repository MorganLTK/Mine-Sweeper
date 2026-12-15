#include "GameManager.hpp"



//Switch on currentScreen to update the game state based on the current screen.
void GameManager::update() {

	//Update the audio manager to handle any audio playback or resource management.
	audio.update();


	switch (currentScreen) {

	case GameScreen::MAIN_MENU:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;

	case GameScreen::DIFFICULTY_SELECT:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;

	//Main game loop
	case GameScreen::GAME: {

		// Store the number of hidden cells and remaining mines before handling input and updating the board model.
		int hiddenBefore = boardModel.hiddenCount();
		int minesBefore = boardModel.minesRemaining();  

		//Handling input and updating the board model
		boardController.handleInput(boardModel);
		boardModel.update();

		//Play audio based on the game state and changes in the board model.
		if (boardModel.gameState == BoardModel::GameState::LOST) {
			audio.playExplosion();
		}
		else if (boardModel.gameState == BoardModel::GameState::WON) {
			audio.playWin();
		}

		// Checks for change once per update instead of playing for every reveal or flag action, which would result in multiple sounds playing at once and overlapping.
		else if (boardModel.hiddenCount() < hiddenBefore) {
			audio.playReveal(); //plays when mine is revealed but only once per update
		}
		else if (boardModel.minesRemaining() != minesBefore) {
			audio.playFlag();
		}

		// Switching screens based on the game state after updating the board model. 
		if (isGameOver()) {
			currentScreen = GameScreen::GAME_OVER;
		}
		else if (boardModel.gameState == BoardModel::GameState::PAUSED) {
			currentScreen = GameScreen::PAUSE_MENU;
		}
		break;
	}

	case GameScreen::PAUSE_MENU:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;

	case GameScreen::GAME_OVER:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	}
}


//drawing the model from corresponding view based on the current screen.
void GameManager::draw() {
	switch (currentScreen) {
	case GameScreen::MAIN_MENU:
		menuView.drawMainMenu(menuModel);
		break;
	case GameScreen::DIFFICULTY_SELECT:
		menuView.drawDifficultySelectMenu(menuModel);
		break;
	case GameScreen::GAME:
		boardView.draw(boardModel);
		break;
	case GameScreen::PAUSE_MENU:
		//boardView.draw(boardModel);
		menuView.drawPauseMenu(menuModel);
		break;
	case GameScreen::GAME_OVER:
		boardView.draw(boardModel);

		if (boardModel.gameState == BoardModel::GameState::WON)
			menuView.drawGameWonMenu(menuModel);
		else
			menuView.drawGameLostMenu(menuModel);

		boardView.drawGameOverStats(boardModel);
		break;
	}
}

// Initializes the game manager, including loading audio and fonts, setting up button actions, and starting a new game.
void GameManager::initialize() {
	audio.load();
	menuView.loadCustomFont();
	boardView.setFont(menuView.getCustomFont());
	menuModel.loadCustomFont();
	menuModel.initializeButtons();
	currentScreen = GameScreen::MAIN_MENU;
	boardModel.startGame();
	setMenuButtonActions();
}


//Sets each individual button in the menu controller to perform a specific action when clicked, such as starting a new game, changing difficulty, or changing game screen.
void GameManager::setMenuButtonActions() {
	//Main Menu
	menuModel.setMenuButtonAction(0, 0, [this]() { currentScreen = GameScreen::DIFFICULTY_SELECT; });
	menuModel.setMenuButtonAction(0, 1, [this]() { shouldExit = true; });

	//Difficulty Select
	menuModel.setMenuButtonAction(1, 0, [this]() {  boardModel.setDifficulty(BoardModel::Difficulty::EASY); boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 1, [this]() { boardModel.setDifficulty(BoardModel::Difficulty::MEDIUM); boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 2, [this]() { boardModel.setDifficulty(BoardModel::Difficulty::HARD); boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 3, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	
	//Pause Menu
	menuModel.setMenuButtonAction(2, 0, [this]() { currentScreen = GameScreen::GAME; boardModel.gameState = BoardModel::GameState::PLAYING; });
	menuModel.setMenuButtonAction(2, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });

	//Game End
	menuModel.setMenuButtonAction(3, 0, [this]() { boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(3, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
}