#include "wasm4.h"
#include "map.h"
#include "tank.h"
#include "bullet.h"
#include "score.h"
#include "bonus.h"

#define BULLETS_PER_PLAYER 3
#define NORMAL_FIRE_COOLDOWN 18
#define RAPID_FIRE_COOLDOWN 6

static struct Bullet bullets[MAX_PLAYERS * BULLETS_PER_PLAYER];
static uint8_t fire_cooldown[MAX_PLAYERS];

void init_bullets(){
    for(int i = 0; i < MAX_PLAYERS * BULLETS_PER_PLAYER; i++)
        bullets[i].is_active = false;
    for(int i = 0; i < MAX_PLAYERS; i++)
        fire_cooldown[i] = 0;
}

void draw_bullets(){
    *DRAW_COLORS = 0x03;   
    for(int i = 0; i < MAX_PLAYERS * BULLETS_PER_PLAYER; i++){
        if(bullets[i].is_active){
            int x = bullets[i].position.x;
            int y = bullets[i].position.y;
            switch (bullets[i].dir) {                          
            case 0: rect(x + 3, y, 2, 3); break;
            case 1: rect(x + 5, y + 3, 3, 2); break;
            case 2: rect(x + 3, y + 5, 2, 3); break;
            default: rect(x, y + 3, 3, 2); break;
            }
        }
    }                 
}

void bullet_start_move(int i){
    int active_bullets = 0;
    int free_slot = -1;
    int max_bullets = tank_has_bonus(i, BONUS_RAPID) ? BULLETS_PER_PLAYER : 1;
    for(int slot = 0; slot < MAX_PLAYERS * BULLETS_PER_PLAYER; slot++){
        if(bullets[slot].is_active && bullets[slot].owner == (uint8_t)i)
            active_bullets++;
        else if(!bullets[slot].is_active && free_slot < 0)
            free_slot = slot;
    }
    if(active_bullets >= max_bullets || fire_cooldown[i] > 0 || free_slot < 0)
        return;

    struct Point position = get_tank_pos(i);
    bullets[free_slot].position = position;
    bullets[free_slot].dir = get_tank_dir(i);
    bullets[free_slot].owner = (uint8_t)i;
    bullets[free_slot].is_active = true;
    tone(1100u | (180u << 16), 7, 65, TONE_PULSE1 | TONE_MODE2);
    fire_cooldown[i] = (uint8_t)(tank_has_bonus(i, BONUS_RAPID) ?
        RAPID_FIRE_COOLDOWN : NORMAL_FIRE_COOLDOWN);
}

void update_bullets(){
    for(int player = 0; player < MAX_PLAYERS; player++){
        if(fire_cooldown[player] > 0)
            fire_cooldown[player]--;
    }

    for(int i = 0; i < MAX_PLAYERS * BULLETS_PER_PLAYER; i++){
        if(bullets[i].is_active){
            // il proiettile avanza
            bullets[i].position.x += DX[bullets[i].dir] * BULLET_SPEED;
            bullets[i].position.y += DY[bullets[i].dir] * BULLET_SPEED;
                
            // Controlla la cella raggiunta dal fronte del proiettile.
            int collision_x = bullets[i].position.x + TILE / 2;
            int collision_y = bullets[i].position.y + TILE / 2;
            switch (bullets[i].dir) {
            case DIR_UP: collision_y = bullets[i].position.y; break;
            case DIR_RIGHT: collision_x = bullets[i].position.x + TILE - 1; break;
            case DIR_DOWN: collision_y = bullets[i].position.y + TILE - 1; break;
            case DIR_LEFT: collision_x = bullets[i].position.x; break;
            }
            int tile_x = collision_x / TILE;
            int tile_y = collision_y / TILE;

            //il proiettile si scontra con qualcosa
            TileType currentTileType = get_tile_type(tile_x, tile_y);
            if(currentTileType != EMPTY){
                bullets[i].is_active = false;
                if(currentTileType == BRICK)
                    destroy_brick(tile_x, tile_y);
                continue;
            }

            //il proiettile colpisce un carro armato
            for(int j = 0; j < MAX_PLAYERS; j++){
                if(j == bullets[i].owner || !is_tank_active(j)) continue; // non colpisco chi spara o carri inattivi
                int tank_x = get_tank_pos(j).x;
                int tank_y = get_tank_pos(j).y;
                if(bullets[i].position.x >= tank_x && bullets[i].position.x < tank_x + TILE &&
                   bullets[i].position.y >= tank_y && bullets[i].position.y < tank_y + TILE){
                    bullets[i].is_active = false;
                    if(tank_absorb_shield_hit(j))
                        break;
                    tank_deactivate(j);
                    //gestione punteggio 
                    add_score(bullets[i].owner);
                    break;
                }
            }
        }   
    }
}