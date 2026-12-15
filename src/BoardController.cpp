#include "BoardController.hpp"
#include "raylib.h"
#include "BoardLayout.hpp"
#include "BoardModel.hpp"

void BoardController::handleInput(GameModel& model) {
	// Cast the GameModel reference to a BoardModel pointer. If the cast fails (i.e., the model is not a BoardModel), return early.
    BoardModel* boardModel = dynamic_cast<BoardModel*>(&model);
    if (!boardModel) return;

    //keyboard input
   
    //Game Paused
    if (IsKeyPressed(KEY_E)) {
		boardModel->gameState = BoardModel::GameState::PAUSED;
    }
	//Toggle Debug Mode
    if (IsKeyPressed(KEY_ONE)) {
        boardModel->debugMode = !boardModel->debugMode;
    }

	if (boardModel->gameState != BoardModel::GameState::PLAYING) {
		return;
	}

    //mouse input
    //Revealing Cell
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		// Get the cell coordinates based on the mouse position using BoardLayout::cellAt(). If a valid cell is returned, reveal the cell at those coordinates in the board model and increment the left click count.
        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());
        if (cell.has_value()) {
            Cell clickedCell = boardModel->getCellAt((int)cell.value().x, (int)cell.value().y);

            if (clickedCell.state != Cell::State::FLAGGED) {
                boardModel->revealCellAt((int)cell.value().x, (int)cell.value().y);
            }

            boardModel->leftClicks++;
        }
    }

    //Flagging Cell
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {

		// Get the cell coordinates based on the mouse position using BoardLayout::cellAt(). If a valid cell is returned, toggle the state of the cell (NONE -> FLAGGED -> UNSURE -> NONE) in the board model and increment the right click count.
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

	// Chording Cell
    if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) {

		// Get the cell coordinates based on the mouse position using BoardLayout::cellAt(). If a valid cell is returned, perform the chord action on that cell in the board model.
        std::optional<Vector2> cell = BoardLayout::cellAt(GetMousePosition());

        if (cell.has_value()) {
            boardModel->chordCellAt((int)cell.value().x, (int)cell.value().y);
        }
    }

    
}