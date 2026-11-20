#pragma once
struct Cell {
	enum class State { NONE, UNSURE, FLAGGED };
	State state;
	bool isMine;
	bool isHidden;

	Cell(bool isHidden = true, bool isMine = false, State state = State::NONE) :  isMine{ isMine }, isHidden{ isHidden }, state { state } {}
};

class BoardModel {
public:
	static constexpr int BOARD_WIDTH = 8;
	static constexpr int BOARD_HEIGHT = 8;
	static constexpr int BOARD_SIZE = BOARD_WIDTH * BOARD_HEIGHT;

	static const int TOTAL_MINES = 10;

	enum class GameState { PLAYING, WON, LOST };

	void initializeBoard();

	bool isMineAt(int x, int y) const;

	int nearbyMinesCount(int x, int y) const;

	Cell getCellStateAt(int x, int y) const;

private:
	
	Cell board[BOARD_WIDTH][BOARD_HEIGHT];

	bool isPointValid(int x, int y) const;

};
