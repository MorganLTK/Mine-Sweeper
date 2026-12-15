#pragma once
#include "Interfaces.hpp"	
#include <optional>
#include "raylib.h"
#include <functional>
#include <array>
#include "BoardLayout.hpp"


//Menu button class for creating buttons in the menu screens, handling their rendering, mouse interaction, and click actions.
class MenuButton{
public:
	// Default constructor for MenuButton, initializes the button with default values.
	MenuButton() = default;
	// Constructor for MenuButton, initializes the button with specified position, text, and font.
	MenuButton(int x, int y, const char* text, Font font) : x(x), y(y), text(text), font(font) {
		this->width = MeasureTextEx(font, text, 20, 1).x + 50; 
		this->height = 50;
	}
	// Draws the button on the screen using the specified font
	void draw(Font font) const;

	// Checks if the mouse is currently over the button, given the mouse position.
	bool isMouseOver(Vector2 mousePos) const { return (mousePos.x >= x && mousePos.x <= x + width && mousePos.y >= y && mousePos.y <= y + height); }

	// Checks if the button has been clicked 
	void checkForClick();

	// Executes the action associated with the button when it is clicked.
	void onClicked() const;

	// Sets the pressed state of the button, indicating whether it has been clicked or not.
	void setIsPressed(bool pressed) { isPressed = pressed; }

	// Sets custom action for the button to perform when clicked, using a std::function<void()>.
	void setAction(std::function<void()> action) { this->action = action; }

private:
	// Indicates whether the button has been pressed or not.
	bool isPressed{ false };

	// Position of the button on the screen (top-left corner).
	int x{};
	int y{};

	// Font used for rendering the button's text.
	Font font{};

	// Text displayed on the button.
	const char* text = "";

	// Dimensions of the button (width and height).
	int width{};
	int height{};

	// Colors for the button's outline, text, and background.
	Color outlineColor = { 197, 0, 60, 255 };
	Color textColor = { 243, 230, 0, 255 };
	Color backgroundColor = { 136,4,37, 255 };

	// Action to be performed when the button is clicked.
	std::function<void()> action;
};


// MenuModel class for managing the state and behavior of the menu screens, including button interactions and updates.
class MenuModel : public GameModel {
public:
	
	// Override the update method from GameModel to handle mouse input from user
	void update() override;


	//update methods for each menu screen, handling mouse input and updating the state of the buttons accordingly.
	void updateMainMenu(const MenuModel& model);

	void updateDifficultySelectMenu(const MenuModel& model);

	void updatePauseMenu(const MenuModel& model);

	void updateGameOverMenu(const MenuModel& model);


	//Getters for each menu screen's buttons.
	MenuButton* getMainMenuButtons() { return mainMenuButtons; }
	MenuButton* getDifficultyButtons() { return difficultyButtons; }
	MenuButton* getPauseMenuButtons() { return pauseMenuButtons; }
	MenuButton* getGameOverButtons() { return gameOverButtons; }

	//Sets the action for a specific button in a specific menu screen, allowing for custom behavior when the button is clicked.
	void setMenuButtonAction(int menuIndex, int buttonIndex, std::function<void()> action);

	//Loads a custom font for rendering text in the menu screens
	void loadCustomFont();

	//Unloads the custom font
	void unloadCustomFont();

	//Returns the custom font used for rendering text in the menu screens
	Font getCustomFont() { return customFont; }

	//Initializes the buttons for each menu screen, setting their positions, sizes, and text labels.
	void initializeButtons();

private:
	// Custom font used for rendering text in the menu screens
	Font customFont;

	// Arrays of buttons for each menu screen, allowing for easy access and management of the buttons in the respective screens.
	MenuButton mainMenuButtons[2];
	MenuButton difficultyButtons[4];	
	MenuButton pauseMenuButtons[2];	
	MenuButton gameOverButtons[2];
	
};