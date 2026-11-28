#pragma once

#include "config.h"
#include "bonus.h"

struct Tank {
    struct Point position;
    uint8_t dir;
    uint8_t moving;          // Remaining pixels in the current step
    bool active;
    bool joined;
    uint16_t shield_timer;
    uint16_t rapid_timer;
    uint16_t speed_timer;
};

void init_tanks();
void draw_tanks();

void tank_active(int index);
void tank_deactivate(int index);
bool is_tank_active(int index);
void tank_join(int index);
bool is_tank_joined(int index);
void tank_start_move(int index, uint8_t dir);
void update_tanks();
void tank_apply_bonus(int index, BonusType type);
bool tank_has_bonus(int index, BonusType type);
bool tank_absorb_shield_hit(int index);

struct Point get_tank_pos(int i);
uint8_t get_tank_dir(int i);