#pragma once
#include <optional>
#include "raylib.h"

struct BoardLayout {

    //size of window
    static constexpr float WINDOW_WIDTH = 1920.0f;
    static constexpr float WINDOW_HEIGHT = 1080.0f;

    //Amount of required empty space around the board
    static constexpr float MARGIN_X = 300.0f;
    static constexpr float MARGIN_Y = 20.0f;


	// Returns the size of a cell, given the number of rows and columns in the board
    static float cellSize(int rows, int columns);

	// Returns the rectangle that bounds the board, given the number of rows and columns in the board
    static Rectangle board(int rows, int columns);

	// Returns the rectangle that bounds a cell, given its row and column
    static Rectangle cellRect(int row, int column);


	// Returns the center of a cell, given its row and column
    static Vector2 cellCenter(int row, int column);


	// Returns the row and column of the cell at a given point, or std::nullopt if the point is outside the board
    static std::optional<Vector2> cellAt(Vector2 point);
};