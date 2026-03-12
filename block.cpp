
#include "block.h"
#include <raylib.h>

Block::Block()
{
    cellSize = 30;
    rotationState = 0;
    Color tempColors[8] = {
        {26, 31, 40, 255},    // darkGrey
        {47, 230, 23, 255},   // green
        {232, 18, 18, 255},   // red
        {226, 116, 17, 255},  // orange
        {237, 234, 4, 255},  // yellow
        {166, 0, 247, 255},  // purple
        {21, 204, 209, 255}, // cyan
        {13, 64, 216, 255}   // blue
    };
    for (int i = 0; i < 8; i++) {
        colors[i] = tempColors[i];
    }
    rowOffset = 0;
    columnOffset = 0;
    rotationCount = 4;
}

void Block::Draw(int offsetX, int offsetY)
{
    int positions[4][2];
    GetCellPositions(positions);
    for (int i = 0; i < 4; i++)
    {
        DrawRectangle(positions[i][1] * cellSize + offsetX,
            positions[i][0] * cellSize + offsetY,
            cellSize - 1, cellSize - 1, colors[id]);
    }
}

void Block::Move(int rows, int columns)
{
    rowOffset += rows;
    columnOffset += columns;
}


void Block::GetCellPositions(int positions[4][2])
{
    for (int i = 0; i < 4; i++)
    {
        int packed = cells[rotationState][i];
        positions[i][0] = (packed / 10) + rowOffset;  // Extract row
        positions[i][1] = (packed % 10) + columnOffset; // Extract column
    }
}
void Block::Rotate()
{
    rotationState++;
    if (rotationState == rotationCount)
    {
        rotationState = 0;
    }
}

void Block::UndoRotation()
{
    rotationState--;
    if (rotationState == -1)
    {
        rotationState = rotationCount - 1;
    }
}