#ifndef RENDER_H
#define RENDER_H

#include "../game_controller.h"

void InitUI();
void Render(GameController *gameController);

void RenderGrid(Grid **grid);
void RenderTetromino(Tetromino *tetromino);
void RenderBag(Bag *bag);
void RenderHold(Tetromino *Tetromino);

#endif // !RENDER_H
