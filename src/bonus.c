#include "wasm4.h"
#include "bonus.h"
#include "map.h"
#include "score.h"
#include "tank.h"

static uint32_t rng_state;
static struct Point bonus_position;
static BonusType bonus_type;
static bool bonus_active;

static uint32_t rnd(void) {
    uint32_t value = rng_state;
    value ^= value << 13;  // XOR with the shifted value
    value ^= value >> 17;
    value ^= value << 5;
    rng_state = value;
    return value;
}

static bool tank_overlaps_bonus(int player) {
    struct Point tank_position = get_tank_pos(player);
    int bonus_left = bonus_position.x * TILE;
    int bonus_top = bonus_position.y * TILE;
    int tank_left = tank_position.x;
    int tank_top = tank_position.y;

    return tank_left < bonus_left + TILE && tank_left + TILE > bonus_left &&
        tank_top < bonus_top + TILE && tank_top + TILE > bonus_top;
}

static bool cell_is_available(int x, int y) {
    if (get_tile_type(x, y) != EMPTY)
        return false;

    bonus_position.x = (int16_t)x;
    bonus_position.y = (int16_t)y;
    for (int player = 0; player < MAX_PLAYERS; player++) {
        if (is_tank_active(player) && tank_overlaps_bonus(player))
            return false;
    }
    return true;
}

void init_bonus(uint32_t seed) {
    rng_state = seed ? seed : 1u;
    bonus_position.x = 0;
    bonus_position.y = 0;
    bonus_type = BONUS_SHIELD;
    bonus_active = false;
}

void spawn_bonus(void) {
    if (bonus_active)
        return;

    int cell_count = MAP_WIDTH * MAP_HEIGHT;
    uint32_t start_index = rnd() % (uint32_t)cell_count;
    for (int offset = 0; offset < cell_count; offset++) {
        int index = (int)((start_index + (uint32_t)offset) % (uint32_t)cell_count);
        int x = index / MAP_HEIGHT;
        int y = index % MAP_HEIGHT;
        if (cell_is_available(x, y)) {
            bonus_type = (BonusType)(rnd() % (uint32_t)BONUS_COUNT);
            bonus_active = true;
            return;
        }
    }
}

void update_bonus(void) {
    if (!bonus_active)
        return;

    for (int player = 0; player < MAX_PLAYERS; player++) {
        if (is_tank_active(player) && tank_overlaps_bonus(player)) {
            tank_apply_bonus(player, bonus_type);
            bonus_active = false;
            return;
        }
    }
}

void draw_bonus(void) {
    if (!bonus_active)
        return;

    int x = bonus_position.x * TILE;
    int y = bonus_position.y * TILE;
    *DRAW_COLORS = 0x02;
    rect(x + 1, y + 1, 6, 6);
    *DRAW_COLORS = 0x03;
    switch (bonus_type) {
    case BONUS_SHIELD:
        line(x + 2, y + 2, x + 5, y + 2);
        line(x + 2, y + 2, x + 2, y + 4);
        line(x + 5, y + 2, x + 5, y + 4);
        line(x + 2, y + 4, x + 3, y + 6);
        line(x + 5, y + 4, x + 4, y + 6);
        line(x + 3, y + 6, x + 4, y + 6);
        break;
    case BONUS_RAPID:
        rect(x + 2, y + 2, 2, 2);
        rect(x + 5, y + 2, 2, 2);
        rect(x + 2, y + 5, 2, 2);
        break;
    case BONUS_SPEED:
        line(x + 1, y + 4, x + 5, y + 4);
        line(x + 3, y + 2, x + 5, y + 4);
        line(x + 3, y + 6, x + 5, y + 4);
        break;
    case BONUS_COUNT:
        break;
    }
}