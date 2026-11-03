#pragma once

#include "config.h"

struct Bullet {
    struct Point position;
    uint8_t dir;  
    uint8_t owner;
    bool is_active;    
};

void init_bullets();
void draw_bullets();
void bullet_start_move(int i);
void update_bullets();

