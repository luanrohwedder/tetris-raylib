#include "tetromino.h"
#include "game_controller.h"
#include "grid.h"
#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>

static float fallTime = 0.0f;

Tetromino *CreateTetromino(Type type)
{
    Tetromino *tetromino = malloc(sizeof(Tetromino));
    tetromino->merged = false;

    switch (type)
    {
    case I:
        tetromino->color = SKYBLUE;
        tetromino->type = I;
        for (int i = 0; i < 4; i++)
            tetromino->position[i] = (Vector2){3 + i, 1};
        break;
    case J:
        tetromino->color = DARKBLUE;
        tetromino->type = J;
        tetromino->position[0] = (Vector2){3, 0};
        for (int i = 0; i < 3; i++)
            tetromino->position[i + 1] = (Vector2){3 + i, 1};
        break;
    case L:
        tetromino->color = ORANGE;
        tetromino->type = L;
        tetromino->position[0] = (Vector2){5, 0};
        for (int i = 0; i < 3; i++)
            tetromino->position[i + 1] = (Vector2){3 + i, 1};
        break;
    case O:
        tetromino->color = YELLOW;
        tetromino->type = O;
        tetromino->position[0] = (Vector2){4, 0};
        tetromino->position[1] = (Vector2){5, 0};
        tetromino->position[2] = (Vector2){4, 1};
        tetromino->position[3] = (Vector2){5, 1};
        break;
    case S:
        tetromino->color = GREEN;
        tetromino->type = S;
        tetromino->position[0] = (Vector2){3, 1};
        tetromino->position[1] = (Vector2){4, 1};
        tetromino->position[2] = (Vector2){4, 0};
        tetromino->position[3] = (Vector2){5, 0};
        break;
    case Z:
        tetromino->color = RED;
        tetromino->type = Z;
        tetromino->position[0] = (Vector2){3, 0};
        tetromino->position[1] = (Vector2){4, 0};
        tetromino->position[2] = (Vector2){4, 1};
        tetromino->position[3] = (Vector2){5, 1};
        break;
    case T:
        tetromino->color = MAGENTA;
        tetromino->type = T;
        tetromino->position[0] = (Vector2){4, 0};
        tetromino->position[1] = (Vector2){3, 1};
        tetromino->position[2] = (Vector2){4, 1};
        tetromino->position[3] = (Vector2){5, 1};
    }

    fallTime = 0.0f;

    return tetromino;
}

void MergeTetrominoToGrid(Grid **grid, Tetromino *tetromino)
{
    for (int i = 0; i < 4; i++)
    {
        int x = tetromino->position[i].x;
        int y = tetromino->position[i].y;

        grid[y][x] = (Grid){.merged = true, .color = tetromino->color};
    }
    tetromino->merged = true;
}

void Rotate(Tetromino *tetromino, Grid **grid, int direction)
{
    Vector2 pivot = tetromino->position[2];
    Vector2 newPos[4];

    for (int i = 0; i < 4; i++)
    {
        int relX = tetromino->position[i].x - pivot.x;
        int relY = tetromino->position[i].y - pivot.y;

        if (direction == 1)
        {
            newPos[i].x = pivot.x - relY;
            newPos[i].y = pivot.y + relX;
        }
        else if (direction == -1)
        {
            newPos[i].x = pivot.x + relY;
            newPos[i].y = pivot.y - relX;
        }

        int x = newPos[i].x;
        int y = newPos[i].y;
        if (x < 0 || x >= COLS || y < 0 || y >= ROWS || grid[y][x].merged)
            return;
    }

    for (int i = 0; i < 4; i++)
        tetromino->position[i] = newPos[i];
}

void Move(Tetromino *tetromino, int dx, int dy)
{
    for (int i = 0; i < 4; i++)
    {
        tetromino->position[i].y += dy;
        tetromino->position[i].x += dx;
    }
}

bool CanMove(Tetromino *tetromino, Grid **grid, int dx, int dy)
{
    for (int i = 0; i < 4; i++)
    {
        int x = tetromino->position[i].x + dx;
        int y = tetromino->position[i].y + dy;

        if (x < 0 || x >= COLS || y < 0 || y >= ROWS)
            return false;

        if (grid[y][x].merged)
            return false;
    }
    return true;
}

void UpdateTetrominoes(Tetromino *tetromino, Grid **grid, float fallDelay)
{
    fallTime += GetFrameTime();

    if (fallTime >= fallDelay)
    {
        Move(tetromino, 0, 1);
        fallTime = 0.0f;
    }

    if (!CanMove(tetromino, grid, 0, 1))
        MergeTetrominoToGrid(grid, tetromino);
}
