#include "MenuView.hpp"

//Override the draw method. Unused so that each menu screen can be drawn with its own method.
void MenuView::draw(GameModel& model){}

//loads a custom font for rendering text in the menu view and sets the texture filter to bilinear for smoother scaling.
void MenuView::loadCustomFont() {
	customFont = LoadFontEx("resources/CyberFont.ttf", 128, NULL, 0);
	SetTextureFilter(customFont.texture, TEXTURE_FILTER_BILINEAR);
}

//unloads the custom font
void MenuView::unloadCustomFont() {
	UnloadFont(customFont);
}

// Main Menu
void MenuView::drawMainMenu(MenuModel model) {

	//background
	ClearBackground(BLACK);
	//title
	const char* text = "MineSweeper";
	Vector2 textPos = { 100, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getMainMenuButtons()[i].draw(customFont);
	}
}

//Difficulty Select
void MenuView::drawDifficultySelectMenu(MenuModel model)  {
	//background
	ClearBackground(BLACK);
	//title
	const char* text = "Select Difficulty";
	Vector2 textPos = { 100, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	//buttons
	for (int i = 0; i < 4; i++) {
		model.getDifficultyButtons()[i].draw(customFont);
	}
}

//PauseMenu
void MenuView::drawPauseMenu(MenuModel model){
	//background
	ClearBackground(BLACK);
	//title
	
	const char* text = "Paused";
	Vector2 textPos = { 100, 50 };
	DrawTextEx(customFont, text, textPos, 128, 1, titleColour);
	//buttons
	for (int i = 0; i < 2; i++) {
		model.getPauseMenuButtons()[i].draw(customFont);
	}
}

//GameLost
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
		model.getGameOverButtons()[i].draw(customFont);
	}

}

//GameWon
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
		model.getGameOverButtons()[i].draw(customFont);
	}
}