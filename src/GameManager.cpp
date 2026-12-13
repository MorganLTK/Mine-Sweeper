#include "GameManager.hpp"


void GameManager::update() {
	
	switch (currentScreen) {
	case GameScreen::MAIN_MENU:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	case GameScreen::DIFFICULTY_SELECT:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	case GameScreen::GAME:
		boardController.handleInput(boardModel);
		if (isGameOver()) {
			currentScreen = GameScreen::GAME_OVER;
		}
		else if (boardModel.gameState == BoardModel::GameState::PAUSED) {
			currentScreen = GameScreen::PAUSE_MENU;
		}
		break;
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
		menuView.drawGameOverMenu(menuModel);
		break;
	}
}

void GameManager::initialize() {
	menuView.loadCustomFont();
	menuModel.loadCustomFont();
	menuModel.initializeButtons();
	currentScreen = GameScreen::MAIN_MENU;
	boardModel.startGame();
	setMenuButtonActions();
}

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