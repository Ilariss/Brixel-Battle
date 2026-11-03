#include "wasm4.h"
#include "map.h"
#include "tank.h"

struct Tank tanks[MAX_PLAYERS];

void init_tanks(){
    //posizioni iniziali
    struct Point start_tiles[MAX_PLAYERS] = {
        {1, 1}, {18, 1}, {1, 16}, {18, 16}
    };

    for (int i = 0; i < MAX_PLAYERS; i++) {
        tanks[i].position.x = (int16_t)(start_tiles[i].x * TILE);
        tanks[i].position.y = (int16_t)(start_tiles[i].y * TILE);
        tanks[i].dir = DIR_UP;
        tanks[i].moving = 0;
        tanks[i].active = false;
        tanks[i].joined = false;
        tanks[i].shield_timer = 0;
        tanks[i].rapid_timer = 0;
        tanks[i].speed_timer = 0;
    }

}

void draw_tanks(){
    static const int8_t dot_offsets[MAX_PLAYERS][2] = {
        {2, 2}, {5, 2}, {2, 5}, {5, 5}
    };

    for(int i = 0; i < MAX_PLAYERS; i++){
        if (!tanks[i].active) continue;
        int x = tanks[i].position.x;
        int y = tanks[i].position.y;

        if (tanks[i].shield_timer > 120 || (tanks[i].shield_timer & 8u)) {
            *DRAW_COLORS = 0x04;
            line(x - 1, y - 1, x + 8, y - 1);
            line(x - 1, y + 8, x + 8, y + 8);
            line(x - 1, y - 1, x - 1, y + 8);
            line(x + 8, y - 1, x + 8, y + 8);
        }

        *DRAW_COLORS = 0x03;
        rect(x + 1, y + 1, 6, 6);                       //corpo
        switch (tanks[i].dir) {                            // cannone
        case 0: rect(x + 3, y, 2, 3); break;
        case 1: rect(x + 5, y + 3, 3, 2); break;
        case 2: rect(x + 3, y + 5, 2, 3); break;
        default: rect(x, y + 3, 3, 2); break;
        }

        *DRAW_COLORS = 0x01;
        for (int dot = 0; dot <= i; dot++)
            rect(x + dot_offsets[dot][0], y + dot_offsets[dot][1], 1, 1);
    }
}

void tank_start_move(int i, uint8_t dir){
    if (tanks[i].moving) return;       // passo gia' in corso: l'input viene ignorato
    //prossima posizione del carro armato
    int x = (tanks[i].position.x + DX[dir]*TILE) / TILE ;
    int y = (tanks[i].position.y + DY[dir]*TILE) / TILE;
    //per la grafica cambio la direzione
    tanks[i].dir = dir; 
    if(get_tile_type(x, y) == EMPTY)             
        tanks[i].moving = TILE;
}

void update_tanks(){
    for(int i = 0; i < MAX_PLAYERS; i++){
        if (tanks[i].shield_timer > 0) tanks[i].shield_timer--;
        if (tanks[i].rapid_timer > 0) tanks[i].rapid_timer--;
        if (tanks[i].speed_timer > 0) tanks[i].speed_timer--;
        if (!tanks[i].active || !tanks[i].moving) continue;

        int speed = tanks[i].speed_timer > 0 ? TANK_SPEED * 2 : TANK_SPEED;
        int step = tanks[i].moving < speed ? tanks[i].moving : speed;
        tanks[i].position.x = (int16_t)(tanks[i].position.x + DX[tanks[i].dir] * step);
        tanks[i].position.y = (int16_t)(tanks[i].position.y + DY[tanks[i].dir] * step);
        tanks[i].moving = (uint8_t)(tanks[i].moving - step);
    }
}

struct Point get_tank_pos(int i){
    return tanks[i].position;
}

uint8_t get_tank_dir(int i){
    return tanks[i].dir;
}

bool is_tank_active(int i){
    return tanks[i].active;
}

void tank_join(int i){
    tanks[i].joined = true;
    tanks[i].active = true;
}

bool is_tank_joined(int i){
    return tanks[i].joined;
}

void tank_active(int i){
    if(tanks[i].active == false)
        tanks[i].active = true;
}

void tank_deactivate(int i){
    tanks[i].active = false;
    tanks[i].moving = 0;
    tanks[i].shield_timer = 0;
    tanks[i].rapid_timer = 0;
    tanks[i].speed_timer = 0;
}

void tank_apply_bonus(int i, BonusType type){
    switch(type){
    case BONUS_SHIELD:
        tanks[i].shield_timer = BONUS_DURATION;
        break;
    case BONUS_RAPID:
        tanks[i].rapid_timer = BONUS_DURATION;
        break;
    case BONUS_SPEED:
        tanks[i].speed_timer = BONUS_DURATION;
        break;
    case BONUS_COUNT:
        break;
    }
}

bool tank_has_bonus(int i, BonusType type){
    switch(type){
    case BONUS_SHIELD:
        return tanks[i].shield_timer > 0;
    case BONUS_RAPID:
        return tanks[i].rapid_timer > 0;
    case BONUS_SPEED:
        return tanks[i].speed_timer > 0;
    case BONUS_COUNT:
        return false;
    }
    return false;
}

bool tank_absorb_shield_hit(int i){
    if (tanks[i].shield_timer == 0)
        return false;
    tanks[i].shield_timer = 0;
    return true;
}