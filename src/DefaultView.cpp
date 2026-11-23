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

				if (model.debugMode && currentCell.isMine) {
					
					cellFillColor = YELLOW;
				}

			}
			else if (!currentCell.isHidden){
				cellFillColor = BLANK;

				if (currentCell.isMine) {
					cellFillColor = YELLOW;
				}
				else {
					
					DrawText(TextFormat("%i", model.nearbyMinesCount(i, j)), BoardLayout::cellCenter(i, j).x, BoardLayout::cellCenter(i, j).y, 12, BLUE);
				}
			}
			
			
			DrawRectangleRec(BoardLayout::cellRect(i, j), cellFillColor);
			
			DrawRectangleLinesEx(BoardLayout::cellRect(i, j ), 2, cellLineColor);

			if(model.debugMode){
				DrawText(TextFormat("%i", model.nearbyMinesCount(i, j)), BoardLayout::cellCenter(i, j).x, BoardLayout::cellCenter(i, j).y, 12, BLUE);
			}
		}            
    }
}

int DefaultView::windowW() { return 1920; }

int DefaultView::windowH() { return 1080; }