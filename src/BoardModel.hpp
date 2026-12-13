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
	static int boardHeight;
	static int boardWidth;
	static const int MAX_BOARD_WIDTH = 32;
	static const int MAX_BOARD_HEIGHT = 32;
	static const int BOARD_SIZE = MAX_BOARD_WIDTH * MAX_BOARD_HEIGHT;

	int leftClicks = 0;
	int rightClicks = 0;
	float elapsedTime = 0.0f;

	
	int totalMines;

	bool debugMode = false;

	enum class GameState { PLAYING, WON, LOST, PAUSED };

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

	void chordCellAt(int x, int y);

	int minesRemaining() const;

	int hiddenCount() const;

	Cell getCellAt(int x, int y);

private:
	int nearbyFlagsCount(int x, int y) const;

	static Cell board[MAX_BOARD_WIDTH][MAX_BOARD_HEIGHT];

	bool isPointValid(int x, int y) const;

	void onFirstClick(int x, int y);

	bool isFirstClick;

	
};
