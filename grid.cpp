#include "grid.h"
#include <iostream>
#include "colors.h"

// Constructor: Initializes grid properties and colors
Grid::Grid()
{
    numRows = 20;      // Number of rows in the grid
    numCols = 10;      // Number of columns in the grid
    cellSize = 30;     // Size of each cell in pixels
    Initialize();      // Fill the grid with 0s (empty)

    // Load cell colors
    Color tempColors[8];
    GetCellColors(tempColors);
    for (int i = 0; i < 8; i++) {
        colors[i] = tempColors[i];
    }
}

// Fill the entire grid with 0 (empty cells)
void Grid::Initialize()
{
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            grid[row][column] = 0;
        }
    }
}

// Print the grid to the console (for debugging)
void Grid::Print()
{
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            std::cout << grid[row][column] << " ";
        }
        std::cout << std::endl;
    }
}

// Draw the grid using Raylib
void Grid::Draw()
{
    // Draw outer border of the grid
    DrawRectangleLines(10, 10, numCols * cellSize + 2, numRows * cellSize + 2, WHITE);

    // Draw each cell with appropriate color
    for (int row = 0; row < numRows; row++)
    {
        for (int column = 0; column < numCols; column++)
        {
            int cellValue = grid[row][column];
            DrawRectangle(column * cellSize + 11, row * cellSize + 11, cellSize - 1, cellSize - 1, colors[cellValue]);
        }
    }
}

// Check if the cell is outside the bounds of the grid
bool Grid::IsCellOutside(int row, int column)
{
    if (row >= 0 && row < numRows && column >= 0 && column < numCols)
    {
        return false;
    }
    return true;
}

// Check if the cell is empty (value 0)
bool Grid::IsCellEmpty(int row, int column)
{
    if (grid[row][column] == 0)
    {
        return true;
    }
    return false;
}

// Clear all full rows in the grid and move others down
int Grid::ClearFullRows()
{
    int completed = 0;  // Number of rows cleared

    // Start from bottom row and move up
    for (int row = numRows - 1; row >= 0; row--) {
        if (IsRowFull(row)) {
            completed++;

            // Move all rows above this one down by one
            for (int r = row; r > 0; r--) {
                for (int col = 0; col < numCols; col++) {
                    grid[r][col] = grid[r - 1][col];
                }
            }

            // Clear the topmost row
            for (int col = 0; col < numCols; col++) {
                grid[0][col] = 0;
            }

            row++;  // Check the same row again since it now has new content
        }
    }

    return completed;
}

// Check if a specific row is full (no empty cells)
bool Grid::IsRowFull(int row)
{
    for (int column = 0; column < numCols; column++)
    {
        if (grid[row][column] == 0)
        {
            return false;
        }
    }
    return true;
}

// Clear all cells in a specific row
void Grid::ClearRow(int row)
{
    for (int column = 0; column < numCols; column++)
    {
        grid[row][column] = 0;
    }
}

// Move a row down by a certain number of positions
void Grid::MoveRowDown(int row, int numRows)
{
    for (int column = 0; column < numCols; column++)
    {
        grid[row + numRows][column] = grid[row][column]; // Copy to new lower row
        grid[row][column] = 0; // Clear original row
    }
}
