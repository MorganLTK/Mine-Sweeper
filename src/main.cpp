/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"
#include "BoardModel.hpp"
#include "BoardView.hpp"
#include "BoardController.hpp"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include "Interfaces.hpp"
#include "GameManager.hpp"
#include "BoardLayout.hpp"


int run() {
	
	
    
    InitWindow(BoardView::windowW(), BoardView::windowH(), "Mine Sweeper");
    InitAudioDevice();
    GameManager gameManager;
    gameManager.initialize();

    RenderTexture2D target = LoadRenderTexture(BoardView::windowW(), BoardView::windowH());
    Shader crtShader = LoadShader(0, "resources/crt.fs");
    
    
   
    SetTargetFPS(60);

    {   
        BoardView view;

        while (!WindowShouldClose() && !gameManager.getShouldExit()) {


            gameManager.update();

                BeginTextureMode(target);
                    gameManager.draw();
                    EndTextureMode();

            BeginDrawing();

            BeginShaderMode(crtShader);
            DrawTextureRec(target.texture, { 0,0, (float)BoardView::windowW(),(float)-BoardView::windowH() }, { 0,0 }, WHITE);

            EndShaderMode();
            
            EndDrawing();
        }
    } // Destroy the view (and unload its textures) before closing the window.
    // Clean and ready to close.
    gameManager.shutdown();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

int main()
{
    return run();
}
