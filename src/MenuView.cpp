#include "MenuView.hpp"

void MenuView::draw(GameModel& model){}


void MenuView::loadCustomFont() {
	customFont = LoadFontEx("resources/CyberFont.ttf", 128, NULL, 0);
	SetTextureFilter(customFont.texture, TEXTURE_FILTER_BILINEAR);
}

void MenuView::unloadCustomFont() {
	UnloadFont(customFont);
}

void MenuView::drawMainMenu(MenuModel model) {

	//background
	ClearBackground(BLACK);
	//title
	const char* text = "MineSweeper";
	Vector2 textPos = { 100, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getMainMenuButtons()[i].draw(customFont, false, false);
	}
}

void MenuView::drawDifficultySelectMenu(MenuModel model)  {
	//background
	ClearBackground(BLACK);
	//title
	const char* text = "Select Difficulty";
	Vector2 textPos = { 100, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	//buttons
	for (int i = 0; i < 4; i++) {
		model.getDifficultyButtons()[i].draw(customFont, false, false);
	}
}

void MenuView::drawPauseMenu(MenuModel model){
	//background
	ClearBackground(BLACK);
	//title
	
	const char* text = "Paused";
	Vector2 textPos = { 100, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getPauseMenuButtons()[i].draw(customFont, false, false);
	}
}

void MenuView::drawGameLostMenu(MenuModel model){
	//background
	ClearBackground(BLACK);
	//title
	const char* text = "Game Lost";
	Vector2 textPos = { (BoardLayout::WINDOW_WIDTH - MeasureTextEx(customFont,text, 128, 1).x) / 2, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	
	//background box 
	Rectangle statsBox = { 750, 230, 420, 370 };
	DrawRectangleRec(statsBox, Fade(BLACK, 0.7f));

	//buttons
	for (int i = 0; i < 2; i++) {
		model.getGameOverButtons()[i].draw(customFont, false, false);
	}

}

void MenuView::drawGameWonMenu(MenuModel model) {
	//background
	ClearBackground(BLACK);
	//title
	const char* text = "Game Won";
	Vector2 textPos = { (BoardLayout::WINDOW_WIDTH - MeasureTextEx(customFont,text, 128, 1).x) / 2, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);

	//background box 
	Rectangle statsBox = { 750, 230, 420, 370 };
	DrawRectangleRec(statsBox, Fade(BLACK, 0.7f));
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getGameOverButtons()[i].draw(customFont, false, false);
	}
}