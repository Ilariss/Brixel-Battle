#include "wasm4.h"
#include "score.h"
#include "tank.h"

int scores[MAX_PLAYERS] = {0};
int record;

static void format_score(char *buffer, int player, int score){
    char *cursor = buffer;
    *cursor++ = 'P';
    *cursor++ = (char)('1' + player);
    *cursor++ = ':';
    *cursor++ = ' ';

    unsigned int value = (unsigned int)score;

    char digits[10];
    unsigned int digit_count = 0;
    do {
        digits[digit_count++] = (char)('0' + value % 10u);
        value /= 10u;
    } while(value > 0u);

    while(digit_count > 0u)
        *cursor++ = digits[--digit_count];
    *cursor = '\0';
}

void init_scores(){
    for(int i = 0; i < MAX_PLAYERS; i++)
        scores[i] = 0;
    //lettura dati di gioco da memoria persistente
    diskr(&record, sizeof(record));
}

void draw_score(){
    *DRAW_COLORS = 0x03;
    char buf[16];
    for(int i = 0; i < MAX_PLAYERS; i++){
        if(!is_tank_joined(i)) continue;
        format_score(buf, i, scores[i]);
        text(buf, i * 40, MAP_HEIGHT * TILE);
    }
}

void add_score(int player){
    scores[player] += 1;
    if(scores[player] > record){
        record = scores[player];
        diskw(&record, sizeof(record));
    }
}