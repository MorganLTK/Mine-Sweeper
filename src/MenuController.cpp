#include "MenuController.hpp"
#include "GameManager.hpp"
#include <iostream>

void MenuController::handleInput(GameModel& model){
	// Cast the GameModel reference to a MenuModel pointer. If the cast fails (i.e., the model is not a MenuModel), return early.
	MenuModel* menuModel = dynamic_cast<MenuModel*>(&model);
	if (!menuModel) return;	

	// Handle mouse input for button clicks based on the current screen in the game manager.
	switch (gameManager->getCurrentScreen()) {
	case GameScreen::MAIN_MENU:
		for (int i = 0; i < 2; i++) {
			if (menuModel->getMainMenuButtons()[i].isMouseOver(GetMousePosition())) {
				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					std::cout << "Button Pressed";
					menuModel->getMainMenuButtons()[i].setIsPressed(true);
				}
			}
		}
		break;

	case GameScreen::DIFFICULTY_SELECT:
		for (int i = 0; i < 4; i++) {
			if (menuModel->getDifficultyButtons()[i].isMouseOver(GetMousePosition())) {
				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					std::cout << "Button Pressed";
					menuModel->getDifficultyButtons()[i].setIsPressed(true);
				}
			}
		}
		break;
	case GameScreen::PAUSE_MENU:
		for (int i = 0; i < 2; i++) {
			if (menuModel->getPauseMenuButtons()[i].isMouseOver(GetMousePosition())) {
				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					std::cout << "Button Pressed";
					menuModel->getPauseMenuButtons()[i].setIsPressed(true);
				}
			}
		}
		break;
	case GameScreen::GAME_OVER:
		for (int i = 0; i < 2; i++) {
			if (menuModel->getGameOverButtons()[i].isMouseOver(GetMousePosition())) {
				if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					std::cout << "Button Pressed";
					menuModel->getGameOverButtons()[i].setIsPressed(true);
				}
			}
		}
		break;
	default:
		break;
	}
	
}

