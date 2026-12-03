#pragma once
#include <optional>
#include "raylib.h"

struct BoardLayout {

    static constexpr float WINDOW_WIDTH = 1920.0f;
    static constexpr float WINDOW_HEIGHT = 1080.0f;

    static constexpr float MARGIN_X = 300.0f;
    static constexpr float MARGIN_Y = 20.0f;


    
    static float cellSize(int rows, int columns);

    static Rectangle board(int rows, int columns);

 
    static Rectangle cellRect(int row, int column);

    static Vector2 cellCenter(int row, int column);

    static std::optional<Vector2> cellAt(Vector2 point);
};