#include "MenuModel.hpp"
#include <span>

//MenuButton implementation
void MenuButton::draw() const {
	DrawRectangle(x, y, width, height, GRAY);
	DrawText(text, x + 10, y + 10, 20, BLACK);
}

bool MenuButton::isMouseOver(Vector2 mousePos) const {
	return (mousePos.x >= x && mousePos.x <= x + width && mousePos.y >= y && mousePos.y <= y + height);
}

void MenuButton::onClicked() const {
	if (action) {
		action();
	}
}

void MenuButton::checkForClick(){
	if(isPressed) {
		onClicked();
		isPressed = false;
	}
}

void MenuModel::update() {

	std::span<MenuButton> allButtons[] = { mainMenuButtons, difficultyButtons, pauseMenuButtons, gameOverButtons };
	for (auto arr : allButtons) {
		for (MenuButton& button : arr) {
			button.checkForClick();
		}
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