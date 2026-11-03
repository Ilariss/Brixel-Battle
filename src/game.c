#include "wasm4.h"
#include "game.h"
#include "bonus.h"

uint32_t frame_count = 0;
static bool players_ready[MAX_PLAYERS] = {false};
static bool game_started = false;
static bool start_requested = false;
static bool game_over = false;
static bool lobby_restart_requested = false;
static int winner_player = -1;
static int players_in_match = 0;

static void draw_record(void);

void init_game(){
    frame_count = 0;
    for(int i = 0; i < MAX_PLAYERS; i++)
        players_ready[i] = false;
    game_started = false;
    start_requested = false;
    game_over = false;
    lobby_restart_requested = false;
    winner_player = -1;
    players_in_match = 0;
    init_map();
    init_tanks();
    init_bullets();
    init_scores();
    init_bonus(0xA341316Cu);
}

void handle_input(int i, uint8_t held, uint8_t pressed){
    if(game_over){
        if(pressed & BUTTON_2)
            lobby_restart_requested = true;
        return;
    }

    if(!game_started){
        if(pressed & BUTTON_1)
            players_ready[i] = true;
        if(i == 0 && (pressed & BUTTON_2))
            start_requested = true;
        return;
    }

    if(!is_tank_active(i)) return;

    // Movimento: si legge lo stato TENUTO, una sola direzione alla volta
    if (held & BUTTON_UP)     
        tank_start_move(i, DIR_UP);
    if (held & BUTTON_RIGHT)   
        tank_start_move(i, DIR_RIGHT);
    if (held & BUTTON_DOWN)    
        tank_start_move(i, DIR_DOWN);
    if (held & BUTTON_LEFT)
        tank_start_move(i, DIR_LEFT);
    if (held & BUTTON_1)
        bullet_start_move(i);
}

void update_game(){
    if(lobby_restart_requested){
        init_game();
        return;
    }
    if(game_over) return;

    if(!game_started){
        if(start_requested){
            if(players_ready[0]){
                players_in_match = 0;
                for(int i = 0; i < MAX_PLAYERS; i++){
                    if(players_ready[i]){
                        tank_join(i);
                        players_in_match++;
                    }
                }
                game_started = true;
            }
            start_requested = false;
        }
        if(!game_started) return;
    }

    frame_count++;
    update_tanks();
    update_bullets();
    update_bonus();
    if(players_in_match >= 2){
        int active_players = 0;
        winner_player = -1;
        for(int i = 0; i < MAX_PLAYERS; i++){
            if(is_tank_active(i)){
                active_players++;
                winner_player = i;
            }
        }
        if(active_players <= 1)
            game_over = true;
    }
    if (frame_count % BONUS_INTERVAL == 0){ //ogni 20 secondi
        spawn_bonus();
    }
}

void draw(){
    if(game_over){
        static const char *const winner_labels[MAX_PLAYERS] = {
            "PLAYER 1 WON", "PLAYER 2 WON", "PLAYER 3 WON", "PLAYER 4 WON"
        };

        *DRAW_COLORS = 0x03;
        text("GAME OVER", 44, 56);
        if(winner_player >= 0)
            text(winner_labels[winner_player], 32, 72);
        else
            text("DRAW", 64, 72);
        text("PRESS Z FOR LOBBY", 24, 96);
        return;
    }

    if(!game_started){
        static const char *const waiting_labels[MAX_PLAYERS] = {
            "P1: WAITING", "P2: WAITING", "P3: WAITING", "P4: WAITING"
        };
        static const char *const ready_labels[MAX_PLAYERS] = {
            "P1: READY", "P2: READY", "P3: READY", "P4: READY"
        };

        *DRAW_COLORS = 0x03;
        text("BRIXEL BATTLE", 28, 16);
        text("PRESS X TO JOIN", 20, 32);
        for(int i = 0; i < MAX_PLAYERS; i++){
            text(players_ready[i] ? ready_labels[i] : waiting_labels[i], 36, 52 + i * 16);
        }
        text(players_ready[0] ? "HOST: Z TO START" : "HOST: PRESS X FIRST", 8, 124);
        return;
    }

    draw_map();
    draw_tanks();
    draw_bullets();
    draw_bonus();
    draw_score();
    draw_record();
}

static void draw_record(void){
    *DRAW_COLORS = 0x03;
    char buf[20] = "RECORD:";
    char digits[10];
    unsigned int value = (unsigned int)record;
    unsigned int digit_count = 0;
    unsigned int cursor = 7;

    do {
        digits[digit_count++] = (char)('0' + value % 10u);
        value /= 10u;
    } while(value > 0u);

    while(digit_count > 0u)
        buf[cursor++] = digits[--digit_count];
    buf[cursor] = '\0';
    text(buf, 0, MAP_HEIGHT * TILE + 8);
}