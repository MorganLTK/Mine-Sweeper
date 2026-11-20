#include "BoardModel.hpp"


void BoardModel::initializeBoard() {

};

bool BoardModel::isMineAt(int x, int y) const{
	return BoardModel::board[x][y].isMine;
};

int BoardModel::nearbyMinesCount(int x, int y) const {
	
};

Cell BoardModel::getCellStateAt(int x, int y) const {
	return BoardModel::board[x][y];
};

bool BoardModel::isPointValid(int x, int y) const {
	return x >= 0 && x < BoardModel::BOARD_WIDTH && y >= 0 && y < BoardModel::BOARD_HEIGHT;
};
