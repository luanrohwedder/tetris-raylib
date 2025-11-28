#include "game_controller.h"
#include "render/render.h"
#include "tetromino.h"
#include <raylib.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*
 * Utils
 */
bool CanCreateTetromino(GameController *gameController)
{
    if (!gameController->current->merged)
        return false;

    for (int i = 0; i < 4; i++)
    {
        int x = gameController->next->position[i].x;
        int y = gameController->next->position[i].y;

        if (IsMerged(gameController->grid, x, y))
        {
            gameController->state = GAMEOVER;
            return false;
        }
    }

    return true;
}

/*
 * Core
 */
void InitGame(GameController *gameController)
{
    gameController->grid = CreateGrid();
    gameController->score = 0;
    gameController->fallDelay = 1.0f;
    gameController->state = PLAYING;

    srand(time(NULL));
    InitBag(&gameController->bag);
    ShuffleBag(gameController->bag.bag);
    ShuffleBag(gameController->bag.nextBag);

    gameController->current = CreateTetromino(GetNext(&gameController->bag));
    gameController->next = CreateTetromino(GetNext(&gameController->bag));
    gameController->hold = NULL;
    gameController->stored = false;

    InitUI();
}

void UpdateGame(GameController *gameController)
{
    if (IsKeyPressed(KEY_P))
    {
        if (gameController->state == PLAYING)
            gameController->state = PAUSED;
        else if (gameController->state == PAUSED)
            gameController->state = PLAYING;
    }

    if (gameController->state == GAMEOVER || gameController->state == PAUSED)
        return;

    if (CanCreateTetromino(gameController))
    {
        gameController->current = gameController->next;
        gameController->next = CreateTetromino(GetNext(&gameController->bag));
        gameController->stored = false;
    }

    if (IsKeyPressed(KEY_LEFT_SHIFT))
    {
        if (gameController->hold == NULL)
        {
            gameController->hold = gameController->current;
            gameController->current = gameController->next;
            gameController->next = CreateTetromino(GetNext(&gameController->bag));
            gameController->stored = true;
        }
        else
        {
            if (!gameController->stored)
            {
                Tetromino *tmp = gameController->hold;
                gameController->hold = gameController->current;
                gameController->current = tmp;
                gameController->stored = true;
            }
        }
    }

    if (IsKeyPressed(KEY_RIGHT) && CanMove(gameController->current, gameController->grid, 1, 0))
        Move(gameController->current, 1, 0);

    if (IsKeyPressed(KEY_LEFT) && CanMove(gameController->current, gameController->grid, -1, 0))
        Move(gameController->current, -1, 0);

    if (IsKeyDown(KEY_DOWN) && CanMove(gameController->current, gameController->grid, 0, 1))
        Move(gameController->current, 0, 1);

    if (IsKeyPressed(KEY_X))
        Rotate(gameController->current, gameController->grid, 1);

    if (IsKeyPressed(KEY_Z))
        Rotate(gameController->current, gameController->grid, -1);

    UpdateTetrominoes(gameController->current, gameController->grid, gameController->fallDelay);
    CheckLineClear(gameController);
}

void DrawGame(GameController *gameController)
{
    ClearBackground(RAYWHITE);
    Render(gameController);
    DrawText(TextFormat("STATE: %d", gameController->state), 650, 30, 30, BLACK);
    DrawText(TextFormat("SCORE: %d", gameController->score), 650, 70, 30, BLACK);
}

/*
 * Gameplay
 */
void CheckLineClear(GameController *gameController)
{
    for (int y = ROWS - 1; y >= 0; y--)
    {
        int clear = 0;
        for (int x = 0; x < COLS; x++)
            if (gameController->grid[y][x].merged)
                clear++;

        if (clear == COLS)
        {
            for (int x = 0; x < COLS; x++)
                gameController->grid[y][x].merged = false;

            for (int dy = y - 1; dy >= 0; dy--)
                memcpy(gameController->grid[dy + 1], gameController->grid[dy], sizeof(Grid) * COLS);
            memset(gameController->grid[0], 0, sizeof(Grid) * COLS * COLS);

            gameController->score += 50;

            y++;
        }
    }
}
