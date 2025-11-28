#ifndef TETROMINO_H
#define TETROMINO_H

#include "grid.h"
#include <raylib.h>
#include <stdbool.h>

typedef enum
{
    I = 0,
    O = 1,
    T = 3,
    S = 4,
    Z = 5,
    J = 6,
    L = 7,
} Type;

typedef struct Tetromino Tetromino;

struct Tetromino
{
    Vector2 position[4];
    Color color;
    Type type;
    bool merged;
};

Tetromino *CreateTetromino(Type type);
void MergeTetrominoToGrid(Grid **grid, Tetromino *tetromino);

/*
 * Movements
 */
void Rotate(Tetromino *tetromino, Grid **grid, int direction);
void Move(Tetromino *tetromino, int dx, int dy);
bool CanMove(Tetromino *tetromino, Grid **grid, int dx, int dy);

/*
 * Core
 */
void UpdateTetrominoes(Tetromino *tetromino, Grid **grid, float fallDelay);
void DrawTetrominoes(Tetromino *tetromino);

#endif // !TETROMINO_H
