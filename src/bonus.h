#pragma once

#include <stdint.h>

typedef enum {
	BONUS_SHIELD,
	BONUS_RAPID,
	BONUS_SPEED,
	BONUS_COUNT
} BonusType;

void init_bonus(uint32_t seed);
void spawn_bonus(void);
void update_bonus(void);
void draw_bonus(void);