#include "game.h"
#include <raylib.h>
#include <stdlib.h>

// Constructor: Initializes game state, grid, audio, and loads blocks
Game::Game()
{
    grid = Grid();                     // Create a new game grid
    GetAllBlocks(blocks);              // Load all Tetris block types
    currentBlock = GetRandomBlock();   // Select the first falling block
    nextBlock = GetRandomBlock();      // Select the next block to show
    gameOver = false;
    score = 0;

    // Initialize audio
    InitAudioDevice();
    music = LoadMusicStream("Sounds/music.mp3");
    PlayMusicStream(music);
    rotateSound = LoadSound("Sounds/rotate.mp3");
    clearSound = LoadSound("Sounds/clear.mp3");

    level = 1;
    linesClearedTotal = 0;
    fallSpeed = 8.0f; // Initial fall speed (lower is faster)
}

// Destructor: Cleans up audio resources
Game::~Game()
{
    UnloadSound(rotateSound);
    UnloadSound(clearSound);
    UnloadMusicStream(music);
    CloseAudioDevice();
}

// Returns a random Tetris block
Block Game::GetRandomBlock()
{
    int randomIndex = rand() % 7;
    return blocks[randomIndex];
}

// Loads all 7 standard Tetris block shapes into the array
void Game::GetAllBlocks(Block blocks[7])
{
    blocks[0] = IBlock();
    blocks[1] = JBlock();
    blocks[2] = LBlock();
    blocks[3] = OBlock();
    blocks[4] = SBlock();
    blocks[5] = TBlock();
    blocks[6] = ZBlock();
}

// Draws the grid, current block, and next block preview
void Game::Draw()
{
    grid.Draw();
    currentBlock.Draw(11, 11); // Position of current block

    // Position preview of the next block depending on its shape
    switch (nextBlock.id)
    {
    case 3: // O block needs special offset
        nextBlock.Draw(255, 290);
        break;
    case 4: // S block
        nextBlock.Draw(255, 280);
        break;
    default:
        nextBlock.Draw(270, 270);
        break;
    }
}

// Handles user input for movement, rotation, or restarting game
void Game::HandleInput()
{
    int keyPressed = GetKeyPressed();

    if (gameOver && keyPressed != 0)
    {
        gameOver = false;
        Reset();
    }

    switch (keyPressed)
    {
    case KEY_LEFT:
        MoveBlockLeft();
        break;
    case KEY_RIGHT:
        MoveBlockRight();
        break;
    case KEY_DOWN:
        MoveBlockDown();
        break;
    case KEY_UP:
        RotateBlock();
        break;
    }
}

// Move the block left if possible
void Game::MoveBlockLeft()
{
    if (!gameOver)
    {
        currentBlock.Move(0, -1); // Attempt to move left
        int positions[4][2];
        currentBlock.GetCellPositions(positions);
        bool outside = false;
        bool fits = true;

        for (int i = 0; i < 4; i++)
        {
            if (grid.IsCellOutside(positions[i][0], positions[i][1])) outside = true;
            if (!grid.IsCellEmpty(positions[i][0], positions[i][1])) fits = false;
        }

        // Undo move if it's invalid
        if (outside || !fits)
        {
            currentBlock.Move(0, 1);
        }
    }
}

// Move the block right if possible
void Game::MoveBlockRight()
{
    if (!gameOver)
    {
        currentBlock.Move(0, 1); // Attempt to move right
        int positions[4][2];
        currentBlock.GetCellPositions(positions);
        bool outside = false;
        bool fits = true;

        for (int i = 0; i < 4; i++)
        {
            if (grid.IsCellOutside(positions[i][0], positions[i][1])) outside = true;
            if (!grid.IsCellEmpty(positions[i][0], positions[i][1])) fits = false;
        }

        // Undo move if it's invalid
        if (outside || !fits)
        {
            currentBlock.Move(0, -1);
        }
    }
}

// Move the block down one step; lock it if it can't move further
bool Game::MoveBlockDown()
{
    if (!gameOver)
    {
        currentBlock.Move(1, 0); // Attempt to move down
        int positions[4][2];
        currentBlock.GetCellPositions(positions);
        bool outside = false;
        bool fits = true;

        for (int i = 0; i < 4; i++)
        {
            if (grid.IsCellOutside(positions[i][0], positions[i][1])) outside = true;
            if (!grid.IsCellEmpty(positions[i][0], positions[i][1])) fits = false;
        }

        if (outside || !fits)
        {
            currentBlock.Move(-1, 0); // Undo move
            LockBlock();              // Fix block to grid
            return false;
        }

        UpdateScore(0, 1); // Award points for manual drop
        return true;
    }
    return false;
}

// Checks if any part of the block is outside the grid
bool Game::IsBlockOutside()
{
    int positions[4][2];
    currentBlock.GetCellPositions(positions);

    for (int i = 0; i < 4; i++)
    {
        if (grid.IsCellOutside(positions[i][0], positions[i][1]))
        {
            return true;
        }
    }
    return false;
}

// Rotate block if possible; undo if invalid
void Game::RotateBlock()
{
    if (!gameOver)
    {
        currentBlock.Rotate(); // Attempt rotation
        int positions[4][2];
        currentBlock.GetCellPositions(positions);
        bool outside = false;
        bool fits = true;

        for (int i = 0; i < 4; i++)
        {
            if (grid.IsCellOutside(positions[i][0], positions[i][1])) outside = true;
            if (!grid.IsCellEmpty(positions[i][0], positions[i][1])) fits = false;
        }

        if (outside || !fits)
        {
            currentBlock.UndoRotation(); // Undo if invalid
        }
        else
        {
            PlaySound(rotateSound);
        }
    }
}

// Locks current block into the grid, checks for row clears, spawns new block
void Game::LockBlock()
{
    int positions[4][2];
    currentBlock.GetCellPositions(positions);

    for (int i = 0; i < 4; i++)
    {
        grid.grid[positions[i][0]][positions[i][1]] = currentBlock.id;
    }

    currentBlock = nextBlock;
    if (!BlockFits())
    {
        gameOver = true;
    }

    nextBlock = GetRandomBlock();

    int rowsCleared = grid.ClearFullRows();
    if (rowsCleared > 0)
    {
        PlaySound(clearSound);
        UpdateScore(rowsCleared, 0);
    }
}

// Checks if the current block fits in the grid without overlapping
bool Game::BlockFits()
{
    int positions[4][2];
    currentBlock.GetCellPositions(positions);
    for (int i = 0; i < 4; i++)
    {
        if (!grid.IsCellEmpty(positions[i][0], positions[i][1]))
        {
            return false;
        }
    }
    return true;
}

// Reset game to starting state
void Game::Reset()
{
    grid.Initialize();
    GetAllBlocks(blocks);
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    score = 0;
}

// Updates score and adjusts level/speed based on cleared lines
void Game::UpdateScore(int linesCleared, int moveDownPoints)
{
    // Award points for lines cleared
    switch (linesCleared)
    {
    case 1: score += 100; break;
    case 2: score += 300; break;
    case 3: score += 500; break;
    case 4: score += 800; break; // Tetris bonus
    }

    // Track level progression
    linesClearedTotal += linesCleared;
    if (linesClearedTotal >= 10 * level)
    {
        level++;
      
        fallSpeed *= 0.9f;               // Increase speed (reduce delay)
    }
}
