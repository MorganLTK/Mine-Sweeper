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
	static constexpr int BOARD_WIDTH = 15;
	static constexpr int BOARD_HEIGHT = 9;
	static constexpr int BOARD_SIZE = BOARD_WIDTH * BOARD_HEIGHT;

	static const int TOTAL_MINES = 20;

	bool debugMode = false;

	enum class GameState { PLAYING, WON, LOST };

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
	
	void revealCellAt(int x, int y);

	void setCellState(int x, int y, Cell::State state);

	void setCellHidden(int x, int y, bool isHidden);

	int nearbyMinesCount(int x, int y);

	Cell getCellAt(int x, int y);

private:
	
	Cell board[BOARD_WIDTH][BOARD_HEIGHT];

	bool isPointValid(int x, int y) const;

};
