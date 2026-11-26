#pragma once
#include "Interfaces.hpp"	
#include <optional>
#include "raylib.h"
#include <functional>
#include <array>


class MenuButton{
public:
	MenuButton(int x, int y, int width, int height, const char* text) : x(x), y(y), width(width), height(height), text(text) {}
	void draw() const;
	bool isMouseOver(Vector2 mousePos) const;
	void checkForClick();
	void onClicked() const;
	void setIsPressed(bool pressed) { isPressed = pressed; }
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

class MenuModel : public GameModel {
public:
	
	void update() override;

	void updateMainMenu(const MenuModel& model);

	void updateDifficultySelectMenu(const MenuModel& model);

	void updatePauseMenu(const MenuModel& model);

	void updateGameOverMenu(const MenuModel& model);

	MenuButton* getMainMenuButtons() { return mainMenuButtons; }
	MenuButton* getDifficultyButtons() { return difficultyButtons; }
	MenuButton* getPauseMenuButtons() { return pauseMenuButtons; }
	MenuButton* getGameOverButtons() { return gameOverButtons; }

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