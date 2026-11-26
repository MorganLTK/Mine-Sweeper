/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"
#include "BoardModel.hpp"
#include "DefaultView.hpp"
#include "BoardController.hpp"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include "Interfaces.hpp"
#include "GameManager.hpp"


int run() {
    BoardModel* model = new BoardModel();
    
    BoardController controller;
    model->startGame();

	GameManager gameManager;
	gameManager.initialize();
    InitWindow(DefaultView::windowW(), DefaultView::windowH(), "Mine Sweeper");
    SetTargetFPS(60);

    {   // Open a scope to control the lifetime of our DefaultView. 
        // The View's textures must live entirely within the Window's lifetime.
        DefaultView view;

        while (!WindowShouldClose()) {
            gameManager.update();

            BeginDrawing();
            gameManager.draw();
            EndDrawing();
        }
    } // Destroy the view (and unload its textures) before closing the window.
    // Clean and ready to close.

    CloseWindow();
    return 0;
}

int main()
{
    return run();
}
