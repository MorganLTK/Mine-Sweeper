#include "BoardController.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include "BoardModel.hpp"

void BoardController::handleInput(GameModel& model) {
    BoardModel* boardModel = dynamic_cast<BoardModel*>(&model);
    if (!boardModel) return;
    //keyboard input
    if (IsKeyPressed(KEY_E)) {
		boardModel->gameState = BoardModel::GameState::PAUSED;
    }

    if (IsKeyPressed(KEY_ONE)) {
        boardModel->debugMode = !boardModel->debugMode;
    }

	if (boardModel->gameState != BoardModel::GameState::PLAYING) {
		return;
	}

    //mouse input
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
        if (cell.has_value()) {
            Cell clickedCell = boardModel->getCellAt((int)cell.value().x, (int)cell.value().y);

            if (clickedCell.state != Cell::State::FLAGGED) {
                boardModel->revealCellAt((int)cell.value().x, (int)cell.value().y);
            }

            boardModel->leftClicks++;
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
        
        if (cell.has_value()) {
            Cell clickedCell = boardModel->getCellAt((int)cell.value().x, (int)cell.value().y);

            if (clickedCell.state == Cell::State::UNSURE) {
                boardModel->setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::NONE);
            }
            else if (clickedCell.state == Cell::State::FLAGGED) {
                boardModel->setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::UNSURE);
            }
            else if (clickedCell.state == Cell::State::NONE) {
                boardModel->setCellState((int)cell.value().x, (int)cell.value().y, Cell::State::FLAGGED);
            }
            
            boardModel->rightClicks++;
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) {

        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());

        if (cell.has_value()) {
            boardModel->chordCellAt((int)cell.value().x, (int)cell.value().y);
        }
    }

    
}