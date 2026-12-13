#pragma once
#include "Interfaces.hpp"	
#include <optional>
#include "raylib.h"
#include <functional>
#include <array>
#include "BoardLayout.hpp"

class MenuButton{
public:
	MenuButton() = default;
	MenuButton(int x, int y, const char* text, Font font) : x(x), y(y), text(text), font(font) {
		this->width = MeasureTextEx(font, text, 20, 1).x + 50; 
		this->height = 50;
	}
	void draw(Font font, bool hovered, bool selected) const;
	bool isMouseOver(Vector2 mousePos) const;
	void checkForClick();
	void onClicked() const;
	void setIsPressed(bool pressed) { isPressed = pressed; }
	void setAction(std::function<void()> action) { this->action = action; }

private:
	bool isPressed{ false };
	int x{};
	int y{};
	Font font{};
	const char* text = "";
	int width{};
	int height{};
	Color outlineColor = { 197, 0, 60, 255 };
	Color textColor = { 243, 230, 0, 255 };
	Color backgroundColor = { 136,4,37, 255 };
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

	void loadCustomFont();

	void unloadCustomFont();

	Font getCustomFont() { return customFont; }

	void initializeButtons();

private:

	Font customFont;

	MenuButton mainMenuButtons[2];
	MenuButton difficultyButtons[4];	
	MenuButton pauseMenuButtons[2];	
	MenuButton gameOverButtons[2];
	
};