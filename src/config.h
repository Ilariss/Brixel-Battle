#pragma once

#include <stdint.h>
#include <stdbool.h>

#define MAX_PLAYERS 4
#define TILE 8          // Dimensioni in pixel di una cella
#define MAP_WIDTH 20    // Righe
#define MAP_HEIGHT 18   // Colonne (ultime due per il punteggio)
#define TANK_SPEED 1    // Pixel per frame
#define BULLET_SPEED 3    // Pixel per frame
#define BONUS_INTERVAL 420 
#define BONUS_DURATION 600

typedef enum { DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_LEFT } Direction;
typedef enum { EMPTY, BRICK, STEEL } TileType;

struct Point {
    int16_t x;
    int16_t y;
};

static const int8_t DX[4] = {0, 1, 0, -1}; //up right down left
static const int8_t DY[4] = {-1, 0, 1, 0};