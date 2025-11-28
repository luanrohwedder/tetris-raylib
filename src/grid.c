#include "grid.h"
#include "game_controller.h"
#include <stdlib.h>

Grid **CreateGrid(void)
{
    Grid **grid = malloc(ROWS * sizeof(Grid *));

    for (int y = 0; y < ROWS; y++)
    {
        grid[y] = malloc(COLS * sizeof(Grid));

        for (int x = 0; x < COLS; x++)
            grid[y][x] = (Grid){.merged = false};
    }
    return grid;
}

bool IsMerged(Grid **grid, int x, int y)
{
    return grid[y][x].merged;
}
