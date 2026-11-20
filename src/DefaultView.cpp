#include "BoardLayout.hpp"
#include "DefaultView.hpp"

void DefaultView::draw(const BoardModel& model) {

    //board cells
    for (int i {0}; i < BoardModel::BOARD_WIDTH; i++) {
		for (int j{ 0 }; j < BoardModel::BOARD_HEIGHT; j++) {
						
			//DrawRectangleRec(BoardLayout::cellRect(i + BoardLayout::Left, j + BoardLayout::Top), WHITE);
			//cell rectangle from BoardLayout
			Rectangle cell = BoardLayout::cellRect(i, j);

			DrawRectangleLinesEx(cell, 2, RED);

		}            
    }
}

int DefaultView::windowW() { return 1920; }

int DefaultView::windowH() { return 1080; }