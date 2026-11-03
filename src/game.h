#pragma once

#include "config.h"
#include "tank.h"
#include "map.h"
#include "bullet.h"
#include "score.h"

void init_game();
void handle_input(int i, uint8_t held, uint8_t pressed);
void update_game();
void draw();