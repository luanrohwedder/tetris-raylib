#include "render.h"
#include <raylib.h>
#include <stddef.h>

void InitUI()
{
}

void Render(GameController *gameController)
{
    RenderGrid(gameController->grid);
    RenderTetromino(gameController->current);
    RenderBag(&gameController->bag);
    RenderHold(gameController->hold);
}

/*
 * Renders
 */
void RenderGrid(Grid **grid)
{
    for (int x = 0; x <= COLS; x++)
        DrawLine(GRIDPOSX + x * CELLSIZE, GRIDPOSY, GRIDPOSX + x * CELLSIZE,
                 GRIDPOSY + ROWS * CELLSIZE, BLACK);
    for (int y = 0; y <= ROWS; y++)
        DrawLine(GRIDPOSX, GRIDPOSY + y * CELLSIZE, GRIDPOSX + COLS * CELLSIZE,
                 GRIDPOSY + y * CELLSIZE, BLACK);

    for (int y = ROWS - 1; y >= 0; y--)
        for (int x = 0; x < COLS; x++)
            if (grid[y][x].merged)
                DrawRectangle(GRIDPOSX + x * CELLSIZE,
                              GRIDPOSY + y * CELLSIZE + 1,
                              CELLSIZE - 1,
                              CELLSIZE - 1,
                              grid[y][x].color);
}

void RenderTetromino(Tetromino *tetromino)
{
    for (int i = 0; i < 4; i++)
    {
        int x = tetromino->position[i].x;
        int y = tetromino->position[i].y;

        DrawRectangle(GRIDPOSX + x * CELLSIZE, GRIDPOSY + y * CELLSIZE + 1,
                      CELLSIZE - 1, CELLSIZE - 1, tetromino->color);
    }
}

void RenderBag(Bag *bag)
{
    int idx = bag->index - 1;

    for (int i = 0; i < 3; i++)
    {
        int tIndex = (idx + i) % 14;

        if (tIndex < 7)
            DrawTetromino(bag->bag[tIndex], tetrominoPos[i]);
        else
            DrawTetromino(bag->nextBag[tIndex - 7], tetrominoPos[i]);
    }
}

void RenderHold(Tetromino *tetromino)
{
    if (tetromino != NULL)
        DrawTetromino(tetromino->type, (Vector2){.x = 150, .y = 150});
}
