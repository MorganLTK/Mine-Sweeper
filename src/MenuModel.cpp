#include "MenuModel.hpp"


//MenuButton implementation
void MenuButton::draw() const {
	DrawRectangle(x, y, width, height, GRAY);
	DrawText(text, x + 10, y + 10, 20, BLACK);
}

bool MenuButton::isMouseOver(Vector2 mousePos) const {
	return (mousePos.x >= x && mousePos.x <= x + width && mousePos.y >= y && mousePos.y <= y + height);
}

void MenuButton::onClicked() const {
	action();
}

void MenuButton::checkForClick(){
	if(isPressed) {
		onClicked();
		isPressed = false;
	}
}

//MenuModel implementation

void MenuModel::drawMainMenu() {
	//background
	ClearBackground(BLACK);
	//title
	DrawText("MineSweeper", 200, 50, 40, RED);
	//buttons
	for (const auto& button : mainMenuButtons) {
		button.draw();
	}
}

void MenuModel::drawDifficultySelectMenu() {
	//background
	ClearBackground(BLACK);
	//title
	DrawText("Select Difficulty", 200, 50, 40, RED);
	//buttons
	for (const auto& button : difficultyButtons) {
		button.draw();
	}
}

void MenuModel::drawPauseMenu() {
	//background
	ClearBackground(BLACK);
	//title
	DrawText("Paused", 200, 50, 40, RED);
	//buttons
	for (const auto& button : pauseMenuButtons) {
		button.draw();
	}
}

void MenuModel::drawGameOverMenu() {
	//background
	ClearBackground(BLACK);
	//title
	DrawText("Game Over", 200, 50, 40, RED);
	//buttons
	for (const auto& button : gameOverButtons) {
		button.draw();
	}
}

void MenuModel::setMenuButtonAction(int menuIndex, int buttonIndex, std::function<void()> action) {
	switch (menuIndex) {
	case 0: // Main Menu
		if (buttonIndex >= 0 && buttonIndex < 2) {
			mainMenuButtons[buttonIndex].setAction(action);
		}
		break;
	case 1: // Difficulty Select Menu
		if (buttonIndex >= 0 && buttonIndex < 4) {
			difficultyButtons[buttonIndex].setAction(action);
		}
		break;
	case 2: // Pause Menu
		if (buttonIndex >= 0 && buttonIndex < 2) {
			pauseMenuButtons[buttonIndex].setAction(action);
		}
		break;
	case 3: // Game Over Menu
		if (buttonIndex >= 0 && buttonIndex < 2) {
			gameOverButtons[buttonIndex].setAction(action);
		}
		break;
	default:
		break;
	}
}