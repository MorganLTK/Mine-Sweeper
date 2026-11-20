#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>

Rectangle BoardLayout::board() {
    float width = BoardModel::BOARD_WIDTH * CellSize;
	float height = BoardModel::BOARD_HEIGHT * CellSize; 
    return { Left, Top, width, height };
}

Rectangle BoardLayout::cellRect(int row, int column) {
    // Assert that the point is within the board:
    assert(row >= 0 && row < BoardModel::BOARD_WIDTH);
    assert(column >= 0 && column < BoardModel::BOARD_HEIGHT);

   

    float x = Left + (row * CellSize);
    float y = Top + (column * CellSize);

    return { x, y, CellSize, CellSize };

}

std::optional<Vector2> BoardLayout::cellAt(Vector2 point) {

    if (!CheckCollisionPointRec(point, board())) {
        return std::nullopt;
    }

    int column = (point.x - Left) / CellSize;
    int row = (point.y - Top) / CellSize;

    Vector2 pos = { column, row };
    return pos;
}