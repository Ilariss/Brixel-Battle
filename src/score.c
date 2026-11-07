#include "wasm4.h"
#include "score.h"
#include "tank.h"

int scores[MAX_PLAYERS] = {0};
static int record = 0;

static int local_player(void){
    return (*NETPLAY & 4u) ? (int)(*NETPLAY & 3u) : -1;
}

static char *append_value(char *cursor, int value){
    char digits[10];
    unsigned int remaining = (unsigned int)value;
    unsigned int digit_count = 0;

    do {
        digits[digit_count++] = (char)('0' + remaining % 10u);
        remaining /= 10u;
    } while(remaining > 0u);

    while(digit_count > 0u)
        *cursor++ = digits[--digit_count];
    return cursor;
}

static char *append_player_value(char *cursor, int player, int value){
    *cursor++ = 'P';
    *cursor++ = (char)('1' + player);
    *cursor++ = ':';
    return append_value(cursor, value);
}

void init_scores(){
    for(int i = 0; i < MAX_PLAYERS; i++)
        scores[i] = 0;

    int saved_records[MAX_PLAYERS] = {0};
    uint32_t bytes_read = diskr(saved_records, sizeof(saved_records));
    record = 0;

    if(bytes_read == sizeof(saved_records)){
        int player = local_player();
        if(player >= 0 && player < MAX_PLAYERS){
            record = saved_records[player];
        } else {
            for(int i = 0; i < MAX_PLAYERS; i++){
                if(saved_records[i] > record)
                    record = saved_records[i];
            }
        }
        diskw(&record, sizeof(record));
    } else if(bytes_read == sizeof(record)){
        record = saved_records[0];
    } else {
        record = 0;
    }
}

void draw_score(){
    *DRAW_COLORS = 0x03;
    char scores_buf[64];
    char record_buf[16] = {'R', ':'};
    char *scores_cursor = scores_buf;
    char *record_cursor = record_buf + 2;
    int has_score = 0;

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

    record_cursor = append_value(record_buf + 2, record);
    *record_cursor = '\0';
    text(record_buf, 0, MAP_HEIGHT * TILE + 8);
}

void add_score(int player){
    if(player < 0 || player >= MAX_PLAYERS) return;
    scores[player] += 1;

    int player_id = local_player();
    int best = 0;
    if(player_id >= 0){
        if(player != player_id) return;
        best = scores[player_id];
    } else {
        for(int i = 0; i < MAX_PLAYERS; i++){
            if(scores[i] > best)
                best = scores[i];
        }
    }

    if(best > record){
        record = best;
        diskw(&record, sizeof(record));
    }
}