#include "wasm4.h"
#include "score.h"
#include "tank.h"

int scores[MAX_PLAYERS] = {0};
static int records[MAX_PLAYERS] = {0};

static int local_player(void){
    return (*NETPLAY & 4u) ? (int)(*NETPLAY & 3u) : -1;
}

static char *append_player_value(char *cursor, int player, int value){
    char digits[10];
    unsigned int remaining = (unsigned int)value;
    unsigned int digit_count = 0;

    *cursor++ = 'P';
    *cursor++ = (char)('1' + player);
    *cursor++ = ':';

    do {
        digits[digit_count++] = (char)('0' + remaining % 10u);
        remaining /= 10u;
    } while(remaining > 0u);

    while(digit_count > 0u)
        *cursor++ = digits[--digit_count];
    return cursor;
}

void init_scores(){
    int saved_records[MAX_PLAYERS] = {0};
    for(int i = 0; i < MAX_PLAYERS; i++)
        scores[i] = 0;
    for(int i = 0; i < MAX_PLAYERS; i++)
        records[i] = 0;

    if(diskr(saved_records, sizeof(saved_records)) == sizeof(saved_records)){
        for(int i = 0; i < MAX_PLAYERS; i++)
            records[i] = saved_records[i];
    }
}

void draw_score(){
    *DRAW_COLORS = 0x03;
    char scores_buf[64];
    char records_buf[64];
    int player = local_player();
    char *scores_cursor = scores_buf;
    char *records_cursor = records_buf;
    int has_score = 0;
    int has_record = 0;

    for(int i = 0; i < MAX_PLAYERS; i++){
        if(!is_tank_joined(i)) continue;
        if(has_score)
            *scores_cursor++ = ' ';
        scores_cursor = append_player_value(scores_cursor, i, scores[i]);
        has_score = 1;
    }

    if(has_score){
        *scores_cursor = '\0';
        text(scores_buf, 0, MAP_HEIGHT * TILE);
    }

    if(player >= 0 && player < MAX_PLAYERS){
        if(is_tank_joined(player)){
            records_cursor = append_player_value(records_cursor, player, records[player]);
            has_record = 1;
        }
    } else if(player < 0){
        for(int i = 0; i < MAX_PLAYERS; i++){
            if(!is_tank_joined(i)) continue;
            if(has_record)
                *records_cursor++ = ' ';
            records_cursor = append_player_value(records_cursor, i, records[i]);
            has_record = 1;
        }
    }

    if(has_record){
        *records_cursor = '\0';
        text(records_buf, 0, MAP_HEIGHT * TILE + 8);
    }
}

void add_score(int player){
    scores[player] += 1;
    if(scores[player] > records[player]){
        records[player] = scores[player];
        diskw(records, sizeof(records));
    }
}