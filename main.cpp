#include <raylib.h>
#include "game.h"
#include "colors.h"
#include <iostream>
double lastUpdateTime = 0;


bool EventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

int main()
{
    // Initialize game window with title and dimensions
    InitWindow(500, 620, "raylib Tetris");
    SetTargetFPS(60); 

    // Load pixel-style font for game UI text
    Font font = LoadFontEx("Font/monogram.ttf", 64, 0, 0);

 
    Game game = Game();

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update music stream buffer
        UpdateMusicStream(game.music);

        // Handle user input (movement, rotation, restart)
        game.HandleInput();

        // Trigger block fall based on level speed
        if (EventTriggered(game.fallSpeed / 20.0f))
        {
            game.MoveBlockDown();
        }

        // Start drawing everything
        BeginDrawing();
        ClearBackground(darkBlue);

     

        // UI labels for score and next block
        DrawTextEx(font, "Score", { 365, 15 }, 38, 2, WHITE);
        DrawTextEx(font, "Next", { 370, 175 }, 38, 2, WHITE);

        // Draw Score box and value
        DrawRectangleRounded({ 320, 55, 170, 60 }, 0.3, 6, lightBlue);
        char scoreText[10];
        sprintf_s(scoreText, "%d", game.score);
        Vector2 textSize = MeasureTextEx(font, scoreText, 38, 2);
        DrawTextEx(font, scoreText, { 320 + (170 - textSize.x) / 2, 65 }, 38, 2, WHITE);

        // Draw Level display
        DrawRectangleRounded({ 320, 125, 170, 40 }, 0.3, 6, lightBlue);
        char levelText[20];
        sprintf_s(levelText, "Level: %d", game.level);
        DrawTextEx(font, levelText, { 330, 130 }, 24, 2, WHITE);

        // Draw Lines Cleared display
        DrawRectangleRounded({ 320, 170, 170, 40 }, 0.3, 6, lightBlue);
        char linesText[20];
        sprintf_s(linesText, "Lines: %d", game.linesClearedTotal);
        DrawTextEx(font, linesText, { 330, 175 }, 24, 2, WHITE);

        // Draw box where next block preview is shown
        DrawRectangleRounded({ 320, 215, 170, 180 }, 0.3, 6, lightBlue);

        // Display Game Over message when applicable
        if (game.gameOver)
        {
            DrawTextEx(font, "GAME OVER", { 320, 450 }, 24, 2, WHITE);
        }

        // Render current block, grid, and next block
        game.Draw();

    
        EndDrawing();
    }

  
    CloseWindow();
    return 0;
}
