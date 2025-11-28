#include "game_controller.h"

int main(void)
{
    InitWindow(1280, 720, "Tetris Clone");
    SetTargetFPS(60);

    GameController game;
    InitGame(&game);

    while (!WindowShouldClose())
    {
        UpdateGame(&game);

        BeginDrawing();
        DrawGame(&game);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
