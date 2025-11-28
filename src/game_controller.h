#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "bag.h"
#include "grid.h"
#include "tetromino.h"

#define ROWS 20
#define COLS 10
#define CELLSIZE 35

#define GRIDPOSX 250
#define GRIDPOSY 45

typedef enum
{
    PLAYING = 0,
    PAUSED = 1,
    GAMEOVER = 2,
} State;

typedef struct
{
    Grid **grid;
    Bag bag;
    Tetromino *current;
    Tetromino *next;
    Tetromino *hold;
    bool stored;
    int score;
    float fallDelay;
    State state;
} GameController;

/*
 * Utils
 */
bool CanCreateTetromino(GameController *gameController);

/*
 * Game Core
 */
void InitGame(GameController *gameController);
void UpdateGame(GameController *gameController);
void DrawGame(GameController *gameController);

/*
 * Gameplay
 */
void CheckLineClear(GameController *gameController);

#endif // !GAME_CONTROLLER_
