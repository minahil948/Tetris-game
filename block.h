
#pragma once
#include "colors.h"

class Block
{
public:
    Block();
    void Draw(int offsetX, int offsetY);
    void Move(int rows, int columns);
    void GetCellPositions(int positions[4][2]);
    void Rotate();
    void UndoRotation();
    int id; 
    int rotationCount;
    int cells[4][4];       // Stores all rotations (packed row*10 + column)
   

private:
    int cellSize;
    int rotationState;
    Color colors[8];
    int rowOffset;
    int columnOffset;
};