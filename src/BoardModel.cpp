#include "BoardModel.hpp"


void BoardModel::initializeBoard() {
	for (int x = 0; x < BoardModel::BOARD_WIDTH; x++) {
		for (int y = 0; y < BoardModel::BOARD_HEIGHT; y++) {
			board[x][y] = Cell(true, false, Cell::State::NONE);
		}
	}
};

void BoardModel::generateRandomMines() {

};


bool BoardModel::isMineAt(int x, int y) const{
	return BoardModel::board[x][y].isMine;
};

int BoardModel::nearbyMinesCount(int x, int y) const {
	int count = 0;
	for (int dx = -1; dx <= 1; dx++) {
		for (int dy = -1; dy <= 1; dy++) {
			if (dx == 0 && dy == 0) continue;

			int nx = x + dx;
			int ny = y + dy;

			if (isPointValid(nx, ny)) {
				if (board[nx][ny].isMine) {
					count++;
				}
			}
		}
	}
	return count;
};

void BoardModel::revealCellAt(int x, int y) {
	board[x][y].isHidden = false;
};

void BoardModel::setCellState(int x, int y, Cell::State state) {
	board[x][y].state = state;
};

Cell BoardModel::getCellAt(int x, int y) const {
	return BoardModel::board[x][y];
};

bool BoardModel::isPointValid(int x, int y) const {
	return x >= 0 && x < BoardModel::BOARD_WIDTH && y >= 0 && y < BoardModel::BOARD_HEIGHT;
};
