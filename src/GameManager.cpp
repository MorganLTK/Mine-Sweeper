#include "GameManager.hpp"


void GameManager::update() {
	audio.update();
	switch (currentScreen) {
	case GameScreen::MAIN_MENU:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	case GameScreen::DIFFICULTY_SELECT:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	case GameScreen::GAME: {


		int hiddenBefore = boardModel.hiddenCount();
		int minesBefore = boardModel.minesRemaining();   // changes when flags change

		boardController.handleInput(boardModel);
		boardModel.update();

		if (boardModel.gameState == BoardModel::GameState::LOST) {
			audio.playExplosion();
		}
		else if (boardModel.gameState == BoardModel::GameState::WON) {
			audio.playWin();
		}
		else if (boardModel.hiddenCount() < hiddenBefore) {
			audio.playReveal(); //plays when mine is revealed but only once per update
		}
		else if (boardModel.minesRemaining() != minesBefore) {
			audio.playFlag();
		}

		if (isGameOver()) {
			currentScreen = GameScreen::GAME_OVER;
		}
		else if (boardModel.gameState == BoardModel::GameState::PAUSED) {
			currentScreen = GameScreen::PAUSE_MENU;
		}
		break;
	}
	case GameScreen::PAUSE_MENU:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	case GameScreen::GAME_OVER:
		menuModel.update();
		menuController.handleInput(menuModel);
		break;
	}
}

void GameManager::draw() {
	switch (currentScreen) {
	case GameScreen::MAIN_MENU:
		menuView.drawMainMenu(menuModel);
		break;
	case GameScreen::DIFFICULTY_SELECT:
		menuView.drawDifficultySelectMenu(menuModel);
		break;
	case GameScreen::GAME:
		boardView.draw(boardModel);
		break;
	case GameScreen::PAUSE_MENU:
		//boardView.draw(boardModel);
		menuView.drawPauseMenu(menuModel);
		break;
	case GameScreen::GAME_OVER:
		boardView.draw(boardModel);
		menuView.drawGameOverMenu(menuModel);
		
		DrawTextEx(menuView.getCustomFont(), TextFormat("Time: %i s", (int)boardModel.elapsedTime), { 800, 250 }, 40, 1, WHITE);
		DrawTextEx(menuView.getCustomFont(), TextFormat("Left clicks: %i", boardModel.leftClicks), { 800, 310 }, 40, 1, WHITE);
		DrawTextEx(menuView.getCustomFont(), TextFormat("Right clicks: %i", boardModel.rightClicks), { 800, 370 }, 40, 1, WHITE);
		break;
	}
}

void GameManager::initialize() {
	audio.load();
	menuView.loadCustomFont();
	boardView.setFont(menuView.getCustomFont());
	menuModel.loadCustomFont();
	menuModel.initializeButtons();
	currentScreen = GameScreen::MAIN_MENU;
	boardModel.startGame();
	setMenuButtonActions();
}

void GameManager::setMenuButtonActions() {
	//Main Menu
	menuModel.setMenuButtonAction(0, 0, [this]() { currentScreen = GameScreen::DIFFICULTY_SELECT; });
	menuModel.setMenuButtonAction(0, 1, [this]() { shouldExit = true; });

	//Difficulty Select
	menuModel.setMenuButtonAction(1, 0, [this]() {  boardModel.setDifficulty(BoardModel::Difficulty::EASY); boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 1, [this]() { boardModel.setDifficulty(BoardModel::Difficulty::MEDIUM); boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 2, [this]() { boardModel.setDifficulty(BoardModel::Difficulty::HARD); boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(1, 3, [this]() { currentScreen = GameScreen::MAIN_MENU; });
	
	//Pause Menu
	menuModel.setMenuButtonAction(2, 0, [this]() { currentScreen = GameScreen::GAME; boardModel.gameState = BoardModel::GameState::PLAYING; });
	menuModel.setMenuButtonAction(2, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });

	//Game End
	menuModel.setMenuButtonAction(3, 0, [this]() { boardModel.startGame(); currentScreen = GameScreen::GAME; });
	menuModel.setMenuButtonAction(3, 1, [this]() { currentScreen = GameScreen::MAIN_MENU; });
}