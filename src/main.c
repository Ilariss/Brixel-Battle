#include "wasm4.h"
#include "game.h"

static uint8_t prev_states[MAX_PLAYERS] = {0};

void start(){
    // Palette: 1 sfondo, 2 mattoni, 3 carri/testo, 4 acciaio/accento 
    PALETTE[0] = 0x0f1a24;
    PALETTE[1] = 0xb4502a;
    PALETTE[2] = 0xe6e6c8;
    PALETTE[3] = 0x6f8cae;

    init_game();    
}

void input(){
    const uint8_t* gamepads[MAX_PLAYERS] = { GAMEPAD1, GAMEPAD2, GAMEPAD3, GAMEPAD4 };

    for (int i = 0; i < MAX_PLAYERS; i++) {
        uint8_t current_state = *gamepads[i];
        uint8_t just_pressed = current_state & (current_state ^ prev_states[i]);

        handle_input(i, current_state, just_pressed);   // sempre, non solo alla pressione
        prev_states[i] = current_state;
    }
}

void update () {
    input();
    update_game(); 
    draw();
}