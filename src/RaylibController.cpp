#include "RaylibController.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"


void RaylibController::handleInput(BoardModel& model) {

    //mouse input
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    
        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
       
        if (cell.has_value() && model.getCellAt((int)cell.value().x, (int)cell.value().y).state != Cell::State::FLAGGED) {
            model.revealCellAt((int)cell.value().x, (int)cell.value().y);
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
        
        if (cell.has_value()) {
            Cell currentCell = model.getCellAt((int)cell.value().x, (int)cell.value().y);

            if (currentCell.state == Cell::State::UNSURE) {
                model.setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::NONE);
            }
            else if (currentCell.state == Cell::State::FLAGGED) {
                model.setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::UNSURE);
            }
            else if (currentCell.state == Cell::State::NONE) {
                model.setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::FLAGGED);
            }
            
          
        }
    }

    if (IsKeyPressed(KEY_ONE)) {
		model.debugMode = !model.debugMode;
    }
}