#include "MenuView.hpp"

void MenuView::draw(GameModel& model){}


void MenuView::drawMainMenu(MenuModel model) {
	//background
	ClearBackground(BLACK);
	//title
	DrawText("MineSweeper", 200, 50, 40, GREEN);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getMainMenuButtons()[i].draw();
	}
}

void MenuView::drawDifficultySelectMenu(MenuModel model)  {
	//background
	ClearBackground(BLACK);
	//title
	DrawText("Select Difficulty", 200, 50, 40, GREEN);
	//buttons
	for (int i = 0; i < 4; i++) {
		model.getDifficultyButtons()[i].draw();
	}
}

void MenuView::drawPauseMenu(MenuModel model){
	//background
	ClearBackground(BLACK);
	//title
	DrawText("Paused", 200, 50, 40, GREEN);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getPauseMenuButtons()[i].draw();
	}
}

void MenuView::drawGameOverMenu(MenuModel model){
	//background
	ClearBackground(BLACK);
	//title
	DrawText("Game Over", 200, 50, 40, GREEN);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getGameOverButtons()[i].draw();
	}
}