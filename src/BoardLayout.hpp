#pragma once
#include <optional>
#include "raylib.h"

struct BoardLayout {
    static constexpr float CELL_SIZE = 80.0f; // Width and height of each cell in pixels.
    static constexpr float LEFT = 20.0f;     // Window x coord of the board's left edge.
    static constexpr float TOP = 20.0f;      // Window y coord of the board's top edge.

    
    static Rectangle board();

 
    static Rectangle cellRect(int row, int column);

    static Vector2 cellCenter(int row, int column);

    static std::optional<Vector2> cellAt(Vector2 point);
};