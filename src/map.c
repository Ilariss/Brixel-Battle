#include "wasm4.h"
#include "map.h"

static const char *const INITAL_MAP[9] = {  // S=STEEL #=BRICK .=EMPTY
    "SSSSSSSSSS",
    "S....#....",
    "S.##.#.##.",
    "S.#......#",
    "S....SS.#.",
    "S.#..S....",
    "S.##..#.#.",
    "S....#....",
    "S........S",
};

// Sprite 8x8 per i MATTONI
const uint8_t BRICK_SPRITE[8] = {
    0b11101111, // Row 0: ### ###
    0b11101111, // Row 1: ### ###
    0b00000000, // Row 2:  fuga   
    0b11111101, // Row 3: ###### #
    0b11111101, // Row 4: ###### #
    0b00000000, // Row 5:  fuga   
    0b10111111, // Row 6: # ######
    0b10111111  // Row 7: # ######
};

// Sprite 8x8 per l'ACCIAIO
const uint8_t STEEL_SPRITE[8] = {
    0b11111111, // Row 0: Bordo chiaro
    0b10000001, // Row 1: Bulloni angolari
    0b10111101, // Row 2: Quadrato interno
    0b10100101, // Row 3: Incroci
    0b10100101, // Row 4: Incroci
    0b10111101, // Row 5: Quadrato interno
    0b10000001, // Row 6: Bulloni angolari
    0b11111111  // Row 7: Bordo chiaro
};

uint8_t map[MAP_WIDTH][MAP_HEIGHT];

void set_symmetric(int x, int y, uint8_t val) {
    int max_x = MAP_WIDTH - 1;
    int max_y = MAP_HEIGHT - 1;
    
    map[x][y]                 = val; // Quadrante Alto-Sinistra
    map[x][max_y - y]         = val; // Quadrante Alto-Destra
    map[max_x - x][y]         = val; // Quadrante Basso-Sinistra
    map[max_x - x][max_y - y] = val; // Quadrante Basso-Destra
}

void init_map() {
    for (int x = 0; x < MAP_WIDTH / 2; x++) {
        for (int y = 0; y < MAP_HEIGHT / 2; y++) {
        
            uint8_t tile_type = EMPTY;
            if (INITAL_MAP[y][x] == 'S') {
                tile_type = STEEL;
            } else if (INITAL_MAP[y][x] == '#') {
                tile_type = BRICK;
            }
            
            set_symmetric(x, y, tile_type);
        }
    }
}

void draw_map() {
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            int px = x * TILE;
            int py = y * TILE;

            if (map[x][y] == BRICK) {
                // Imposta i colori: 
                // Cifra destra (1)  = colore per i bit 0 (Fuga -> Colore Sfondo/1)
                // Cifra sinistra (2) = colore per i bit 1 (Mattone -> Colore Marrone/2)
                *DRAW_COLORS = 0x21;
                
                blit(BRICK_SPRITE, px, py, 8, 8, BLIT_1BPP);

            } else if (map[x][y] == STEEL) {
                // Imposta i colori:
                // Cifra destra (4)  = colore per i bit 0 (Metallo scuro/4)
                // Cifra sinistra (3) = colore per i bit 1 (Dettagli chiari/3)
                *DRAW_COLORS = 0x34;
                
                blit(STEEL_SPRITE, px, py, 8, 8, BLIT_1BPP);
            }
        }
    }
}
  
TileType get_tile_type(int x, int y){
    if(x < 0 || y < 0 || x >= MAP_WIDTH || y >= MAP_HEIGHT)
        return STEEL; // (andrebbe fuori dalla mappa)
    return map[x][y];
}

void destroy_brick(int x, int y){
    map[x][y] = EMPTY;
}