#include "BoardLayout.hpp"
#include "DefaultView.hpp"

void DefaultView::draw(const BoardModel& model) {
	ClearBackground(BLACK);
    //board cells
    for (int i {0}; i < BoardModel::BOARD_WIDTH; i++) {
		for (int j{ 0 }; j < BoardModel::BOARD_HEIGHT; j++) {
						
			Cell currentCell = model.getCellAt(i, j);
			

			Color cellFillColor{ BLANK };
			Color cellLineColor{ BLANK };

			if (currentCell.isHidden) {
				cellFillColor = RED ;

				
				switch (currentCell.state)
				{
				case Cell::State::FLAGGED:
					cellLineColor = YELLOW;
					break;

				case Cell::State::UNSURE:
					cellLineColor = BLUE;
					break;

				case Cell::State::NONE:
					cellLineColor = BLACK;
					break;
				}

				if (currentCell.isMine) {
					if (model.debugMode || model.gameState == BoardModel::GameState::LOST) {
						cellFillColor = YELLOW;
					}
				}
				

			}
			else if (!currentCell.isHidden){
				cellFillColor = BLANK;

				if (currentCell.isMine) {
					cellFillColor = YELLOW;
				}
				
			}
			
			
			DrawRectangleRec(BoardLayout::cellRect(i, j), cellFillColor);
			
			DrawRectangleLinesEx(BoardLayout::cellRect(i, j ), 2, cellLineColor);

		
			if(model.debugMode || !currentCell.isHidden && !currentCell.isMine){
				if (model.nearbyMinesCount(i, j) > 0)
				DrawText(TextFormat("%i", model.nearbyMinesCount(i, j)), BoardLayout::cellCenter(i, j).x, BoardLayout::cellCenter(i, j).y, 12, BLUE);
			}

			if (model.gameState != BoardModel::GameState::PLAYING) {
				const int gameOverFontSize = 72;
				Color gameOverColor{ BLANK };
				if (model.gameState == BoardModel::GameState::LOST) {
					
					gameOverColor = PURPLE;
					DrawText("Game Lost", windowW() / 2 - MeasureText("Game Lost", gameOverFontSize) / 2, windowH() / 2 - gameOverFontSize / 2, 76, gameOverColor);
				}
				if (model.gameState == BoardModel::GameState::WON) {
					
					gameOverColor = LIME;
					DrawText("Game Won!", windowW() / 2 - MeasureText("Game Won!", gameOverFontSize) / 2, windowH() / 2 - gameOverFontSize / 2, 76, gameOverColor);
				}
				
			}
			
		}            
    }
}

int DefaultView::windowW() { return BoardLayout::board().width + BoardLayout::CELL_SIZE/2; }

int DefaultView::windowH() { return BoardLayout::board().height + BoardLayout::CELL_SIZE/2; }