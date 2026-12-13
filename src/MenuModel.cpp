#include "MenuModel.hpp"
#include <span>

//MenuButton implementation
// MenuButton implementation

void MenuButton::draw(Font font, bool hovered, bool selected) const {

	
	Color background = backgroundColor;
	Color border = outlineColor;
	
	int width = this->width;
	int height = this->height;

	float cut = 12;

	//polygon points
	Vector2 p1 = { x, y };
	Vector2 p2 = { x + width - cut, y };
	Vector2 p3 = { x + width, y + height / 2 };
	Vector2 p4 = { x + width - cut, y + height };
	Vector2 p5 = { x, y + height };

	
	DrawTriangle(p1, p2, p3, background);
	DrawTriangle(p1, p3, p4, background);
	DrawTriangle(p1, p4, p5, background);

	
	DrawLineEx(p1, p2, 1.5f, border);
	DrawLineEx(p2, p3, 1.5f, border);
	DrawLineEx(p3, p4, 1.5f, border);
	DrawLineEx(p4, p5, 1.5f, border);
	DrawLineEx(p5, p1, 1.5f, border);

	
	DrawTextEx(font, text, { (float)x + 10, (float)y + 10 }, 20, 1, textColor);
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
void MenuModel::initializeButtons() {
	mainMenuButtons[0] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 150, "Start Game", customFont };
	mainMenuButtons[1] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 250, "Exit", customFont };
	
	difficultyButtons[0] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 150, "Easy", customFont };
	difficultyButtons[1] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 250, "Medium", customFont };
	difficultyButtons[2] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 350, "Hard", customFont };
	difficultyButtons[3] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 450, "Back", customFont };
	
	pauseMenuButtons[0] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 150, "Resume", customFont };
	pauseMenuButtons[1] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 250, "Exit to Main Menu", customFont };
		
	gameOverButtons[0] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 150, "Restart", customFont };
	gameOverButtons[1] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 4 - 200, 250, "Exit to Main Menu", customFont };
		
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

void MenuModel::loadCustomFont() {
	customFont = LoadFontEx("resources/CyberFont.ttf", 128, NULL, 0);
	SetTextureFilter(customFont.texture, TEXTURE_FILTER_BILINEAR);
}

void MenuModel::unloadCustomFont() {
	UnloadFont(customFont);
}