#ifndef BAG_H
#define BAG_H

#include "tetromino.h"
#include <raylib.h>

#define SIZE 20

extern Vector2 tetrominoPos[3];

typedef struct
{
    Type bag[7];
    Type nextBag[7];
    int index;
} Bag;

void InitBag(Bag *bag);
void ShuffleBag(Type *bag);
Type GetNext(Bag *bag);

void DrawTetromino(Type type, Vector2 position);

#endif // !BAG_H
