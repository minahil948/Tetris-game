#include "block.h"

class LBlock : public Block {
public:
    LBlock() {
        id = 1;
        rotationCount = 4;
        // Rotation 0
        cells[0][0] = 0 * 10 + 2; // Row 0, Column 2
        cells[0][1] = 1 * 10 + 0;
        cells[0][2] = 1 * 10 + 1;
        cells[0][3] = 1 * 10 + 2;
        // Rotation 1
        cells[1][0] = 0 * 10 + 1;
        cells[1][1] = 1 * 10 + 1;
        cells[1][2] = 2 * 10 + 1;
        cells[1][3] = 2 * 10 + 2;
        // Rotation 2
        cells[2][0] = 1 * 10 + 0;
        cells[2][1] = 1 * 10 + 1;
        cells[2][2] = 1 * 10 + 2;
        cells[2][3] = 2 * 10 + 0;
        // Rotation 3
        cells[3][0] = 0 * 10 + 0;
        cells[3][1] = 0 * 10 + 1;
        cells[3][2] = 1 * 10 + 1;
        cells[3][3] = 2 * 10 + 1;
        Move(0, 3);
    }
};

class JBlock : public Block {
public:
    JBlock() {
        id = 2;
        rotationCount = 4;
        // Rotation 0
        cells[0][0] = 0 * 10 + 0;
        cells[0][1] = 1 * 10 + 0;
        cells[0][2] = 1 * 10 + 1;
        cells[0][3] = 1 * 10 + 2;
        // Rotation 1
        cells[1][0] = 0 * 10 + 1;
        cells[1][1] = 0 * 10 + 2;
        cells[1][2] = 1 * 10 + 1;
        cells[1][3] = 2 * 10 + 1;
        // Rotation 2
        cells[2][0] = 1 * 10 + 0;
        cells[2][1] = 1 * 10 + 1;
        cells[2][2] = 1 * 10 + 2;
        cells[2][3] = 2 * 10 + 2;
        // Rotation 3
        cells[3][0] = 0 * 10 + 1;
        cells[3][1] = 1 * 10 + 1;
        cells[3][2] = 2 * 10 + 0;
        cells[3][3] = 2 * 10 + 1;
        Move(0, 3);
    }
};

class IBlock : public Block {
public:
    IBlock() {
        id = 3;
        rotationCount = 2;
        // Rotation 0 (horizontal)
        cells[0][0] = 1 * 10 + 0;
        cells[0][1] = 1 * 10 + 1;
        cells[0][2] = 1 * 10 + 2;
        cells[0][3] = 1 * 10 + 3;
        // Rotation 1 (vertical)
        cells[1][0] = 0 * 10 + 2;
        cells[1][1] = 1 * 10 + 2;
        cells[1][2] = 2 * 10 + 2;
        cells[1][3] = 3 * 10 + 2;
        // Duplicate rotations
        for (int i = 0; i < 4; i++) {
            cells[2][i] = cells[0][i];
            cells[3][i] = cells[1][i];
        }
        Move(-1, 3);
    }
};

class OBlock : public Block {
public:
    OBlock() {
        id = 4;
        rotationCount = 1;
        // Single rotation
        cells[0][0] = 0 * 10 + 0;
        cells[0][1] = 0 * 10 + 1;
        cells[0][2] = 1 * 10 + 0;
        cells[0][3] = 1 * 10 + 1;
        // Copy to other rotations
        for (int r = 1; r < 4; r++) {
            for (int c = 0; c < 4; c++) {
                cells[r][c] = cells[0][c];
            }
        }
        Move(0, 4);
    }
};

class SBlock : public Block {
public:
    SBlock() {
        id = 5;
        rotationCount = 4;
        // Rotation 0
        cells[0][0] = 0 * 10 + 1;
        cells[0][1] = 0 * 10 + 2;
        cells[0][2] = 1 * 10 + 0;
        cells[0][3] = 1 * 10 + 1;
        // Rotation 1
        cells[1][0] = 0 * 10 + 1;
        cells[1][1] = 1 * 10 + 1;
        cells[1][2] = 1 * 10 + 2;
        cells[1][3] = 2 * 10 + 2;
        // Rotation 2
        cells[2][0] = 1 * 10 + 1;
        cells[2][1] = 1 * 10 + 2;
        cells[2][2] = 2 * 10 + 0;
        cells[2][3] = 2 * 10 + 1;
        // Rotation 3
        cells[3][0] = 0 * 10 + 0;
        cells[3][1] = 1 * 10 + 0;
        cells[3][2] = 1 * 10 + 1;
        cells[3][3] = 2 * 10 + 1;
        Move(0, 3);
    }
};

class TBlock : public Block {
public:
    TBlock() {
        id = 6;
        rotationCount = 4;
        // Rotation 0
        cells[0][0] = 0 * 10 + 1;
        cells[0][1] = 1 * 10 + 0;
        cells[0][2] = 1 * 10 + 1;
        cells[0][3] = 1 * 10 + 2;
        // Rotation 1
        cells[1][0] = 0 * 10 + 1;
        cells[1][1] = 1 * 10 + 1;
        cells[1][2] = 1 * 10 + 2;
        cells[1][3] = 2 * 10 + 1;
        // Rotation 2
        cells[2][0] = 1 * 10 + 0;
        cells[2][1] = 1 * 10 + 1;
        cells[2][2] = 1 * 10 + 2;
        cells[2][3] = 2 * 10 + 1;
        // Rotation 3
        cells[3][0] = 0 * 10 + 1;
        cells[3][1] = 1 * 10 + 0;
        cells[3][2] = 1 * 10 + 1;
        cells[3][3] = 2 * 10 + 1;
        Move(0, 3);
    }
};

class ZBlock : public Block {
public:
    ZBlock() {
        id = 7;
        rotationCount = 4;
        // Rotation 0
        cells[0][0] = 0 * 10 + 0;
        cells[0][1] = 0 * 10 + 1;
        cells[0][2] = 1 * 10 + 1;
        cells[0][3] = 1 * 10 + 2;
        // Rotation 1
        cells[1][0] = 0 * 10 + 2;
        cells[1][1] = 1 * 10 + 1;
        cells[1][2] = 1 * 10 + 2;
        cells[1][3] = 2 * 10 + 1;
        // Rotation 2
        cells[2][0] = 1 * 10 + 0;
        cells[2][1] = 1 * 10 + 1;
        cells[2][2] = 2 * 10 + 1;
        cells[2][3] = 2 * 10 + 2;
        // Rotation 3
        cells[3][0] = 0 * 10 + 1;
        cells[3][1] = 1 * 10 + 0;
        cells[3][2] = 1 * 10 + 1;
        cells[3][3] = 2 * 10 + 0;
        Move(0, 3);
    }
};