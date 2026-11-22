#include "BoardLayout.hpp"
#include "DefaultView.hpp"

void DefaultView::draw(const BoardModel& model) {
	ClearBackground(BLACK);
    //board cells
    for (int i {0}; i < BoardModel::BOARD_WIDTH; i++) {
		for (int j{ 0 }; j < BoardModel::BOARD_HEIGHT; j++) {
						
			
			

			Color cellFillColor{ BLANK };
			
			if (model.getCellAt(i, j).isHidden) {
				cellFillColor = RED ;
			}
			else{
				cellFillColor = BLANK;
			}
			DrawRectangleRec(BoardLayout::cellRect(i, j), cellFillColor);


			Color cellLineColor{ BLANK };
			switch (model.getCellAt(i,j).state)
			{
			case Cell::State::FLAGGED:
				cellLineColor = YELLOW;
				break;

			case Cell::State::UNSURE:
				cellLineColor = BLUE;
				break;

			case Cell::State::NONE:
				cellLineColor = BLANK;
				break;
			}
			
			DrawRectangleLinesEx(BoardLayout::cellRect(i, j ), 2, cellLineColor);
		}            
    }
}

int DefaultView::windowW() { return 1920; }

int DefaultView::windowH() { return 1080; }