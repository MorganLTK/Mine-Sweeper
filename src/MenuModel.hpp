#pragma once
#include <optional>
#include "raylib.h"
#include <functional>
#include <array>


class MenuButton {
public:
	MenuButton(int x, int y, int width, int height, const char* text) : x(x), y(y), width(width), height(height), text(text) {}
	void draw() const;
	bool isMouseOver(Vector2 mousePos) const;
	void checkForClick();
	void onClicked() const;
	void setAction(std::function<void()> action) { this->action = action; }

private:
	bool isPressed{ false };
	int x;
	int y;
	int width;
	int height;
	const char* text;
	std::function<void()> action;
};

class MenuModel {
public:
	
	void drawMainMenu();

	void drawDifficultySelectMenu();

	void drawPauseMenu();

	void drawGameOverMenu();

	void updateMainMenu();

	void updateDifficultySelectMenu();

	void updatePauseMenu();

	void updateGameOverMenu();

	void setMenuButtonAction(int menuIndex, int buttonIndex, std::function<void()> action);

private:
	

	MenuButton mainMenuButtons[2]{
		MenuButton{ 200, 150, 200, 50, "Start Game" },
		MenuButton{ 200, 250, 200, 50, "Exit" }
	};

	MenuButton difficultyButtons[4]{
		MenuButton{ 200, 150, 200, 50, "Easy" },
		MenuButton{ 200, 250, 200, 50, "Medium" },
		MenuButton{ 200, 350, 200, 50, "Hard" },
		MenuButton{ 200, 450, 200, 50, "Back" }
	};	

	MenuButton pauseMenuButtons[2]{
		MenuButton{ 200, 150, 200, 50, "Resume" },
		MenuButton{ 200, 250, 200, 50, "Exit to Main Menu" }
	};

	MenuButton gameOverButtons[2]{
		MenuButton{ 200, 150, 200, 50, "Restart" },
		MenuButton{ 200, 250, 200, 50, "Exit to Main Menu" }
	};
	
};