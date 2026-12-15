#include "BoardLayout.hpp"
#include "BoardView.hpp"


/// Draws the current state of the board model to the screen.
void BoardView::draw(GameModel& model) {

	// Cast the GameModel reference to a BoardModel pointer. If the cast fails (i.e., the model is not a BoardModel), return early.
	BoardModel* boardModel = dynamic_cast<BoardModel*>(&model);
	if (!boardModel) return;

	// Clear the background to black before drawing the board and its cells.
	ClearBackground(BLACK);

    //board cells
    for (int i {0}; i < BoardModel::boardHeight; i++) {
		for (int j{ 0 }; j < BoardModel::boardWidth; j++) {
						
			// Get the current cell from the board model at the specified row (i) and column (j).
			Cell currentCell = boardModel->getCellAt(i, j);
			
			// Setting up local variables for the fill color and line color of the cell, initialized to BLANK.
			Color cellFillColor{ BLANK };
			Color cellLineColor{ BLANK };

			// Determine the fill and line colors based on the state of the current cell (hidden, flagged, unsure, or revealed).
			if (currentCell.isHidden) {
				cellFillColor = cellColor;

				
				switch (currentCell.state)
				{
				case Cell::State::FLAGGED:
					cellLineColor = flagColor;
					break;

				case Cell::State::UNSURE:
					cellLineColor = unsureColor;
					break;

				case Cell::State::NONE:
					cellLineColor = BLACK;
					break;
				}


				// Draw mines on top of hidden cells if debug mode is enabled or if the game is lost.
				if (currentCell.isMine) {
					if (boardModel->debugMode || boardModel->gameState == BoardModel::GameState::LOST) {
						cellFillColor = flagColor;
					}
				}
			}
			// If the cell is not hidden, set the fill color to BLANK. If it's a mine, set the fill color to flagColor to reveal it.
			else if (!currentCell.isHidden){
				cellFillColor = BLANK;

				if (currentCell.isMine) {
					cellFillColor = flagColor;
				}
				
			}
			
			// Draw the cell rectangle with the determined fill and line colors.
			DrawRectangleRec(BoardLayout::cellRect(i, j), cellFillColor);
			
			// Draw the outline of the cell rectangle with a line.
			DrawRectangleLinesEx(BoardLayout::cellRect(i, j ), 2, cellLineColor);

			// If the cell is revealed and not a mine, draw the number of nearby mines in the center of the cell.
			if(boardModel->debugMode || !currentCell.isHidden && !currentCell.isMine){
				if (boardModel->nearbyMinesCount(i, j) > 0)
				DrawText(TextFormat("%i", boardModel->nearbyMinesCount(i, j)), BoardLayout::cellCenter(i, j).x, BoardLayout::cellCenter(i, j).y, 12, numberColor);
			}	
		}            
    }

	// Draw the number of remaining mines and the elapsed time in the top-left corner of the window.
	DrawTextEx(customFont, TextFormat("Mines: %i", boardModel->minesRemaining()), { 40, 40 }, 40, 1, numberColor);

	// Draw the elapsed time in seconds in the top-left corner of the window, below the mines count.
	DrawTextEx(customFont, TextFormat("Time: %i", (int)boardModel->elapsedTime), { 40, 100 }, 40, 1, numberColor);
}

void BoardView::drawGameOverStats(BoardModel& model)
{
	DrawTextEx(customFont, TextFormat("Time: %i s", (int)model.elapsedTime), { 800, 250 }, 40, 1, WHITE);
	DrawTextEx(customFont, TextFormat("Left clicks: %i", model.leftClicks), { 800, 310 }, 40, 1, WHITE);
	DrawTextEx(customFont, TextFormat("Right clicks: %i", model.rightClicks), { 800, 370 }, 40, 1, WHITE);
}

// Returns the width of the window, which is defined by the BoardLayout class.
int BoardView::windowW() { return BoardLayout::WINDOW_WIDTH; }

// Returns the height of the window, which is defined by the BoardLayout class.
int BoardView::windowH() { return BoardLayout::WINDOW_HEIGHT; }