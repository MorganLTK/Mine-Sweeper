#pragma once
#include "Interfaces.hpp"

struct Cell {
	enum class State { NONE, UNSURE, FLAGGED };
	State state;
	bool isMine;
	bool isHidden;

	Cell(bool isHidden = true, bool isMine = false, State state = State::NONE) :  isMine{ isMine }, isHidden{ isHidden }, state { state } {}
};

class BoardModel : public GameModel {
public:
	static int boardWidth;
	static int boardHeight;
	static const int MAX_BOARD_WIDTH = 16;
	static const int MAX_BOARD_HEIGHT = 16;
	static const int BOARD_SIZE = MAX_BOARD_WIDTH * MAX_BOARD_HEIGHT;

	int totalMines = 20;

	bool debugMode = false;

	enum class GameState { PLAYING, WON, LOST };

	enum class Difficulty {EASY, MEDIUM, HARD};
	Difficulty difficulty;
	GameState gameState = GameState::PLAYING;
	void update() override;
	void initializeBoard();

	void generateRandomMines();

	void startGame();

	bool isWinConditionMet() const;

	void flagAllMines();

	void markAllWrongFlags();

	void onGameLost();

	void onGameWon();

	void checkForWinCondition();

	void setDifficulty(Difficulty difficulty);

	void revealCellAt(int x, int y);

	void setCellState(int x, int y, Cell::State state);

	void setCellHidden(int x, int y, bool isHidden);

	int nearbyMinesCount(int x, int y);

	Cell getCellAt(int x, int y);

private:
	
	Cell board[MAX_BOARD_WIDTH][MAX_BOARD_HEIGHT];

	bool isPointValid(int x, int y) const;

};
