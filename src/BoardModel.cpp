#include "BoardModel.hpp"


void BoardModel::initializeBoard() {
	for (int x = 0; x < BoardModel::BOARD_WIDTH; x++) {
		for (int y = 0; y < BoardModel::BOARD_HEIGHT; y++) {
			board[x][y] = Cell(true, false, Cell::State::NONE);
		}
	}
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

Cell BoardModel::getCellStateAt(int x, int y) const {
	return BoardModel::board[x][y];
};

bool BoardModel::isPointValid(int x, int y) const {
	return x >= 0 && x < BoardModel::BOARD_WIDTH && y >= 0 && y < BoardModel::BOARD_HEIGHT;
};
