#ifndef GRID_H
#define GRID_H

#include <raylib.h>

typedef struct
{
    bool merged;
    Color color;
} Grid;

Grid **CreateGrid(void);
bool IsMerged(Grid **grid, int x, int y);

#endif // !GRID_H
