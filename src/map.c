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

// 8x8 sprite for BRICKS
const uint8_t BRICK_SPRITE[8] = {
    0b11101111, // Row 0: ### ###
    0b11101111, // Row 1: ### ###
    0b00000000, // Row 2: gap
    0b11111101, // Row 3: ###### #
    0b11111101, // Row 4: ###### #
    0b00000000, // Row 5: gap
    0b10111111, // Row 6: # ######
    0b10111111  // Row 7: # ######
};

// 8x8 sprite for STEEL
const uint8_t STEEL_SPRITE[8] = {
    0b11111111, // Row 0: Light border
    0b10000001, // Row 1: Corner bolts
    0b10111101, // Row 2: Inner square
    0b10100101, // Row 3: Cross
    0b10100101, // Row 4: Cross
    0b10111101, // Row 5: Inner square
    0b10000001, // Row 6: Corner bolts
    0b11111111  // Row 7: Light border
};

uint8_t map[MAP_WIDTH][MAP_HEIGHT];

void set_symmetric(int x, int y, uint8_t val) {
    int max_x = MAP_WIDTH - 1;
    int max_y = MAP_HEIGHT - 1;
    
    map[x][y]                 = val; // Top-left quadrant
    map[x][max_y - y]         = val; // Top-right quadrant
    map[max_x - x][y]         = val; // Bottom-left quadrant
    map[max_x - x][max_y - y] = val; // Bottom-right quadrant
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
                // Set the colors:
                // Right digit (1) = color for 0 bits (gap -> background/color 1)
                // Left digit (2) = color for 1 bits (brick -> brown/color 2)
                *DRAW_COLORS = 0x21;
                
                blit(BRICK_SPRITE, px, py, 8, 8, BLIT_1BPP);

            } else if (map[x][y] == STEEL) {
                // Set the colors:
                // Right digit (4) = color for 0 bits (dark metal/4)
                // Left digit (3) = color for 1 bits (light details/3)
                *DRAW_COLORS = 0x34;
                
                blit(STEEL_SPRITE, px, py, 8, 8, BLIT_1BPP);
            }
        }
    }
}
  
TileType get_tile_type(int x, int y){
    if(x < 0 || y < 0 || x >= MAP_WIDTH || y >= MAP_HEIGHT)
        return STEEL; // Outside the map
    return map[x][y];
}

void destroy_brick(int x, int y){
    map[x][y] = EMPTY;
}