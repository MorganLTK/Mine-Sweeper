#include "BoardLayout.hpp"
#include "DefaultView.hpp"

void DefaultView::draw(GameModel& model) {
	BoardModel* boardModel = dynamic_cast<BoardModel*>(&model);
	if (!boardModel) return;

	ClearBackground(BLACK);
    //board cells
    for (int i {0}; i < BoardModel::boardHeight; i++) {
		for (int j{ 0 }; j < BoardModel::boardWidth; j++) {
						
			Cell currentCell = boardModel->getCellAt(i, j);
			

			Color cellFillColor{ BLANK };
			Color cellLineColor{ BLANK };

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

				if (currentCell.isMine) {
					if (boardModel->debugMode || boardModel->gameState == BoardModel::GameState::LOST) {
						cellFillColor = flagColor;
					}
				}
				

			}
			else if (!currentCell.isHidden){
				cellFillColor = BLANK;

				if (currentCell.isMine) {
					cellFillColor = flagColor;
				}
				
			}
			
			
			DrawRectangleRec(BoardLayout::cellRect(i, j), cellFillColor);
			
			DrawRectangleLinesEx(BoardLayout::cellRect(i, j ), 2, cellLineColor);

		
			if(boardModel->debugMode || !currentCell.isHidden && !currentCell.isMine){
				if (boardModel->nearbyMinesCount(i, j) > 0)
				DrawText(TextFormat("%i", boardModel->nearbyMinesCount(i, j)), BoardLayout::cellCenter(i, j).x, BoardLayout::cellCenter(i, j).y, 12, numberColor);
			}	
		}            
    }

	DrawTextEx(customFont, TextFormat("Mines: %i", boardModel->minesRemaining()), { 40, 40 }, 40, 1, numberColor);

	DrawTextEx(customFont, TextFormat("Time: %i", (int)boardModel->elapsedTime), { 40, 100 }, 40, 1, numberColor);
}

int DefaultView::windowW() { return BoardLayout::WINDOW_WIDTH; }

int DefaultView::windowH() { return BoardLayout::WINDOW_HEIGHT; }