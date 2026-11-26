#include "GameManager.hpp"

void GameManager::update() {
	
	switch (currentScreen) {
	case GameScreen::MAIN_MENU:
		
		break;
	case GameScreen::DIFFICULTY_SELECT:
		
		break;
	case GameScreen::GAME:
		controller.handleInput(model);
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
		menuModel.drawMainMenu();
		break;
	case GameScreen::DIFFICULTY_SELECT:
		menuModel.drawDifficultySelectMenu();
		break;
	case GameScreen::GAME:
		boardView.draw(model);
		break;
	case GameScreen::PAUSE_MENU:
		menuModel.drawPauseMenu();
		break;
	case GameScreen::GAME_OVER:
		menuModel.drawGameOverMenu();
		break;
	}
}

void GameManager::setMenuButtonActions() {
	menuModel.setMenuButtonAction(0, 0, [this]() { currentScreen = GameScreen::DIFFICULTY_SELECT; });
	menuModel.setMenuButtonAction(0, 1, [this]() { CloseWindow(); });
	menuModel.setMenuButtonAction(1, 0, [this]() { model.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	menuModel.setMenuButtonAction(1, 2, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	menuModel.setMenuButtonAction(2, 0, [this]() { currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(2, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	menuModel.setMenuButtonAction(3, 0, [this]() { model.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(3, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
}