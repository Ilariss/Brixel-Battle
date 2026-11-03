#pragma once
#include <stdbool.h>
#include "config.h"

void set_symmetric(int x, int y, uint8_t val);
TileType get_tile_type(int x, int y);
void destroy_brick(int x, int y);

void init_map();
void draw_map();
