#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>

Rectangle BoardLayout::board() {
    float width = BoardModel::BOARD_WIDTH * CellSize;
	float height = BoardModel::BOARD_HEIGHT * CellSize; 
    return { Left, Top, width, CellSize };
}

Rectangle BoardLayout::cellRect(int index) {
    // Assert that the index is valid:
    assert(index >= 0 && index < BoardModel::BOARD_WIDTH * BoardModel::BOARD_HEIGHT);

    float x = Left + (index * CellSize);

    return { x, Top, CellSize, CellSize };
}

std::optional<int> BoardLayout::cellAt(Vector2 point) {

    if (!CheckCollisionPointRec(point, board())) {
        return std::nullopt;
    }

    // calculate which cell the point is inside
    for (int i = 0; i < BoardModel::BOARD_WIDTH * BoardModel::BOARD_HEIGHT; i++) {

        if (CheckCollisionPointRec(point, cellRect(i))) {
            return i;
        }
    }
    return std::nullopt;
}