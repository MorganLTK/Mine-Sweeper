#include "RaylibController.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include <iostream>

void RaylibController::handleInput(BoardModel& model) {

    //mouse input
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    
        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
        std::cout << "Left Click Pressed"; 
        if (cell.has_value()) {                    
            model.revealCellAt((int)cell.value().x, (int)cell.value().y);
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
        std::cout << "Right Click Pressed";
        if (cell.has_value()) {

            model.setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::FLAGGED);

        }
    }
}