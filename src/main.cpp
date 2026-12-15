#include "raylib.h"
#include "BoardView.hpp"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include "GameManager.hpp"



int run() {
	
	//Initializing the window and audio device
    InitWindow(BoardView::windowW(), BoardView::windowH(), "MineSweeper");
    InitAudioDevice();
    
	//Creating GameManager instance and initializing it.
    GameManager gameManager;
    gameManager.initialize();

	// Loading the CRT shader and setting up the render texture for drawing the game.
    RenderTexture2D target = LoadRenderTexture(BoardView::windowW(), BoardView::windowH());
    Shader crtShader = LoadShader(0, "resources/crt.fs");
    
    
   
    SetTargetFPS(60);
    {   
		// Main game loop. Checking if window should close and if the game manager indicates that the game should exit.
        while (!WindowShouldClose() && !gameManager.getShouldExit()) {

			//updating the GameManager
            gameManager.update();

			// Drawing the game to the render texture and then applying the shader effect before displaying it on the screen.
            BeginTextureMode(target);
            gameManager.draw();
            EndTextureMode();

			//Applying shader effect to the render texture and drawing it to the screen.
            BeginDrawing();
            BeginShaderMode(crtShader);
            DrawTextureRec(target.texture, { 0,0, (float)BoardView::windowW(),(float)-BoardView::windowH() }, { 0,0 }, WHITE);
            EndShaderMode();
            EndDrawing();
        }
    }  
	//Calling all shutdown and cleanup functions before exiting the program.
    gameManager.shutdown();
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

int main()
{
    return run();
}
