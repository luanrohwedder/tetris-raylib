#include "bag.h"
#include <stdlib.h>
#include <string.h>
#include <strings.h>

Vector2 tetrominoPos[3];

void InitBag(Bag *bag)
{
    bag->index = 0;
    memcpy(bag->bag, (Type[]){I, J, L, O, T, S, Z}, sizeof(bag->bag));
    memcpy(bag->nextBag, (Type[]){I, J, L, O, T, S, Z}, sizeof(bag->nextBag));

    int f = 0;
    for (int i = 0; i < 3; i++)
    {
        tetrominoPos[i].x = 700;
        tetrominoPos[i].y = 400 + f;
        f += 100;
    }
}

void ShuffleBag(Type *bag)
{
    for (int i = 6; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int aux = bag[i];
        bag[i] = bag[j];
        bag[j] = aux;
    }
}

Type GetNext(Bag *bag)
{
    Type tetromino;

    if (bag->index < 7)
        tetromino = bag->bag[bag->index];
    else if (bag->index < 14)
        tetromino = bag->nextBag[bag->index - 7];

    bag->index++;

    if (bag->index == 7)
        ShuffleBag(bag->bag);
    else if (bag->index == 14)
        ShuffleBag(bag->nextBag);

    if (bag->index >= 14)
        bag->index = 0;

    return tetromino;
}

void DrawTetromino(Type type, Vector2 position)
{
    switch (type)
    {
    case I:
        for (int i = 0; i < 4; i++)
            DrawRectangle(position.x + (SIZE * i), position.y, SIZE, SIZE, SKYBLUE);
        break;
    case J:
        DrawRectangle(position.x, position.y, SIZE, SIZE, DARKBLUE);
        DrawRectangle(position.x, position.y + SIZE, SIZE, SIZE, DARKBLUE);
        DrawRectangle(position.x + SIZE, position.y + SIZE, SIZE, SIZE, DARKBLUE);
        DrawRectangle(position.x + SIZE * 2, position.y + SIZE, SIZE, SIZE, DARKBLUE);
        break;
    case L:
        DrawRectangle(position.x, position.y + SIZE, SIZE, SIZE, ORANGE);
        DrawRectangle(position.x + SIZE, position.y + SIZE, SIZE, SIZE, ORANGE);
        DrawRectangle(position.x + SIZE * 2, position.y + SIZE, SIZE, SIZE, ORANGE);
        DrawRectangle(position.x + SIZE * 2, position.y, SIZE, SIZE, ORANGE);
        break;
    case O:
        DrawRectangle(position.x, position.y, SIZE, SIZE, YELLOW);
        DrawRectangle(position.x + SIZE, position.y, SIZE, SIZE, YELLOW);
        DrawRectangle(position.x, position.y + SIZE, SIZE, SIZE, YELLOW);
        DrawRectangle(position.x + SIZE, position.y + SIZE, SIZE, SIZE, YELLOW);
        break;
    case S:
        DrawRectangle(position.x, position.y + SIZE, SIZE, SIZE, GREEN);
        DrawRectangle(position.x + SIZE, position.y + SIZE, SIZE, SIZE, GREEN);
        DrawRectangle(position.x + SIZE, position.y, SIZE, SIZE, GREEN);
        DrawRectangle(position.x + SIZE * 2, position.y, SIZE, SIZE, GREEN);
        break;
    case Z:
        DrawRectangle(position.x, position.y, SIZE, SIZE, RED);
        DrawRectangle(position.x + SIZE, position.y, SIZE, SIZE, RED);
        DrawRectangle(position.x + SIZE, position.y + SIZE, SIZE, SIZE, RED);
        DrawRectangle(position.x + SIZE * 2, position.y + SIZE, SIZE, SIZE, RED);
        break;
    case T:
        DrawRectangle(position.x + SIZE, position.y, SIZE, SIZE, PURPLE);
        DrawRectangle(position.x, position.y + SIZE, SIZE, SIZE, PURPLE);
        DrawRectangle(position.x + SIZE, position.y + SIZE, SIZE, SIZE, PURPLE);
        DrawRectangle(position.x + SIZE * 2, position.y + SIZE, SIZE, SIZE, PURPLE);
        break;
    }
}
