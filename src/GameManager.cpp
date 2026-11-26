#include "GameManager.hpp"

void GameManager::update() {
	
	switch (currentScreen) {
	case GameScreen::MAIN_MENU:
		
		break;
	case GameScreen::DIFFICULTY_SELECT:
		
		break;
	case GameScreen::GAME:
		controller.handleInput(boardModel);
		break;
	case GameScreen::PAUSE_MENU:
		
		break;
	case GameScreen::GAME_OVER:
		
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
		menuView.drawPauseMenu(menuModel);
		break;
	case GameScreen::GAME_OVER:
		menuView.drawGameOverMenu(menuModel);
		break;
	}
}

void GameManager::initialize() {
	currentScreen = GameScreen::GAME;
	boardModel.startGame();
	setMenuButtonActions();
}

void GameManager::setMenuButtonActions() {
	menuModel.setMenuButtonAction(0, 0, [this]() { currentScreen = GameScreen::DIFFICULTY_SELECT; });
	menuModel.setMenuButtonAction(0, 1, [this]() { CloseWindow(); });
	menuModel.setMenuButtonAction(1, 0, [this]() { boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	menuModel.setMenuButtonAction(1, 2, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	menuModel.setMenuButtonAction(2, 0, [this]() { currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(2, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	menuModel.setMenuButtonAction(3, 0, [this]() { boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(3, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
}