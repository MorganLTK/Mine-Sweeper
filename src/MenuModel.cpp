#include "MenuModel.hpp"
#include <span>

//MenuButton implementation
// MenuButton implementation

void MenuButton::draw(Font font) const {

	// Set the fill and border colors 
	Color background = backgroundColor;
	Color border = outlineColor;
	
	//Set width and height to local variables for easier access
	int width = this->width;
	int height = this->height;

	// Set the cut value for the button shape
	float cut = 12;

	//polygon points for custom button shape
	Vector2 p1 = { x, y };
	Vector2 p2 = { x + width - cut, y };
	Vector2 p3 = { x + width, y + height / 2 };
	Vector2 p4 = { x + width - cut, y + height };
	Vector2 p5 = { x, y + height };

	// Draw the button shape using triangles and lines
	DrawTriangle(p1, p2, p3, background);
	DrawTriangle(p1, p3, p4, background);
	DrawTriangle(p1, p4, p5, background);

	DrawLineEx(p1, p2, 1.5f, border);
	DrawLineEx(p2, p3, 1.5f, border);
	DrawLineEx(p3, p4, 1.5f, border);
	DrawLineEx(p4, p5, 1.5f, border);
	DrawLineEx(p5, p1, 1.5f, border);

	// Draw the button text
	DrawTextEx(font, text, { (float)x + 10, (float)y + 10 }, 20, 1, textColor);
}

// Executes the action associated with the button when it is clicked.
void MenuButton::onClicked() const {
	if (action) {
		action();
	}
}

//Checks if the button has been clicked and calls the action, then sets isPressed to false so the action only happens once per click.
void MenuButton::checkForClick(){
	if(isPressed) {
		onClicked();
		isPressed = false;
	}
}


//Loops through all buttons and checks for clicks.
void MenuModel::update() {

	std::span<MenuButton> allButtons[] = { mainMenuButtons, difficultyButtons, pauseMenuButtons, gameOverButtons };
	for (auto arr : allButtons) {
		for (MenuButton& button : arr) {
			button.checkForClick();
		}
	}
}

// Initializes the buttons for the main menu, difficulty select menu, pause menu, and game over menu with their respective positions, text, and font.
void MenuModel::initializeButtons() {
	mainMenuButtons[0] = MenuButton{ 100, 250, "Start Game", customFont };
	mainMenuButtons[1] = MenuButton{ 100, 325, "Exit", customFont };
	
	difficultyButtons[0] = MenuButton{ 100, 250, "Easy", customFont };
	difficultyButtons[1] = MenuButton{ 100, 325, "Medium", customFont };
	difficultyButtons[2] = MenuButton{ 100, 400, "Hard", customFont };
	difficultyButtons[3] = MenuButton{ 100, 475, "Back", customFont };
	
	pauseMenuButtons[0] = MenuButton{ 100, 250, "Resume", customFont };
	pauseMenuButtons[1] = MenuButton{ 100, 325, "Exit to Main Menu", customFont };
		
	gameOverButtons[0] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 2 - 200, 450, "Restart", customFont };
	gameOverButtons[1] = MenuButton{ (int)BoardLayout::WINDOW_WIDTH / 2 - 200, 530, "Exit to Main Menu", customFont };
		
}

// Sets the action for a specific button in a specific menu.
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


//Loads custom font and sets the texture filter to bilinear for smoother scaling.
void MenuModel::loadCustomFont() {
	customFont = LoadFontEx("resources/CyberFont.ttf", 128, NULL, 0);
	SetTextureFilter(customFont.texture, TEXTURE_FILTER_BILINEAR);
}

//Unloads the custom font.
void MenuModel::unloadCustomFont() {
	UnloadFont(customFont);
}