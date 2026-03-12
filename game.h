
#pragma once
#include "grid.h"
#include "blockss.cpp"

class Game
{
public:
    Game();
    ~Game();
    void Draw();
    void HandleInput();
    bool MoveBlockDown();
    bool gameOver;
    int score;
    Music music;
    int level;
    int linesClearedTotal;
    float fallSpeed;

private:
    void MoveBlockLeft();
    void MoveBlockRight();
    Block GetRandomBlock();
    void GetAllBlocks(Block blocks[7]);
    bool IsBlockOutside();
    void RotateBlock();
    void LockBlock();
    bool BlockFits();
    void Reset();
    void UpdateScore(int linesCleared, int moveDownPoints);
    Grid grid;
    Block blocks[7];
    Block currentBlock;
    Block nextBlock;
    Sound rotateSound;
    Sound clearSound;
};