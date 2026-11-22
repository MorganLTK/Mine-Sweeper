#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>

Rectangle BoardLayout::board() {
    float width = BoardModel::BOARD_WIDTH * CELL_SIZE;
	float height = BoardModel::BOARD_HEIGHT * CELL_SIZE; 
    return { LEFT, TOP, width, height };
}

Rectangle BoardLayout::cellRect(int row, int column) {
    // Assert that the point is within the board:
    assert(row >= 0 && row < BoardModel::BOARD_WIDTH);
    assert(column >= 0 && column < BoardModel::BOARD_HEIGHT);

   

    float x = LEFT + (row * CELL_SIZE);
    float y = TOP + (column * CELL_SIZE);

    return { x, y, CELL_SIZE, CELL_SIZE };

}

Vector2 BoardLayout::cellCenter(int row, int column) {

    assert(row >= 0 && row < BoardModel::BOARD_WIDTH);
    assert(column >= 0 && column < BoardModel::BOARD_HEIGHT);

    float x = LEFT + (row * CELL_SIZE) + CELL_SIZE/2;
    float y = TOP + (column * CELL_SIZE) + CELL_SIZE / 2;

    return { x, y };
}

std::optional<Vector2> BoardLayout::cellAt(Vector2 point) {

    if (!CheckCollisionPointRec(point, board())) {
        return std::nullopt;
    }

    int x = (point.x - LEFT) / CELL_SIZE;
    int y = (point.y - TOP) / CELL_SIZE;

   
    return Vector2{ (float)x, (float)y };
}