#include "BoardLayout.hpp"
#include "BoardModel.hpp"
#include <cassert>


// Returns the rectangle that bounds the board, given the number of rows and columns in the board
Rectangle BoardLayout::board(int rows, int columns) {
    float size = cellSize(rows, columns);

    float width = columns * size;
    float height = rows * size;

    float x = (WINDOW_WIDTH - width) / 2;
    float y = (WINDOW_HEIGHT - height) / 2;

    return { x, y, width, height };
}


// Returns the size of a cell, given the number of rows and columns in the board
float BoardLayout::cellSize(int rows, int columns) {
    float availableWidth = WINDOW_WIDTH - (MARGIN_X * 2);
    float availableHeight = WINDOW_HEIGHT - (MARGIN_Y * 2);

    float cellWidth = availableWidth / columns;
    float cellHeight = availableHeight / rows;

    return std::min(cellWidth, cellHeight);
}


// Returns the rectangle that bounds a cell, given its row and column
Rectangle BoardLayout::cellRect(int row, int column) {
    // Assert that the point is within the board:
    assert(row >= 0 && row < BoardModel::boardHeight);
    assert(column >= 0 && column < BoardModel::boardWidth);

    float size = cellSize(BoardModel::boardHeight, BoardModel::boardWidth);
    Rectangle boardRect = board(BoardModel::boardHeight, BoardModel::boardWidth);

    float x = boardRect.x + (column * size);
    float y = boardRect.y + (row * size);

    return { x, y, size, size };

}


// Returns the center of a cell, given its row and column
Vector2 BoardLayout::cellCenter(int row, int column) {

    Rectangle rect = cellRect(row, column);

    return {rect.x + rect.width / 2,rect.y + rect.height / 2 };
}

// Returns the row and column of the cell at a given point, or std::nullopt if the point is outside the board
std::optional<Vector2> BoardLayout::cellAt(Vector2 point) {

    Rectangle boardRect = board( BoardModel::boardHeight, BoardModel::boardWidth);

    if (!CheckCollisionPointRec(point, boardRect)) {
        return std::nullopt;
    }

    float size = cellSize(BoardModel::boardHeight, BoardModel::boardWidth);

    int column = static_cast<int>((point.x - boardRect.x) / size);
    int row = static_cast<int>((point.y - boardRect.y) / size);

    return Vector2{ (float)row, (float)column };
}