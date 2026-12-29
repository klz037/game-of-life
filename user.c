#include "user.h"

void generate_glider(char *board){
    // could clear board first
    board[GET(3, 2)] = ALIVE;
    board[GET(4, 3)] = ALIVE;
    board[GET(3, 4)] = ALIVE;
    board[GET(2, 4)] = ALIVE;
    board[GET(4, 4)] = ALIVE;
}

void generate_K(char* board){
    int col = 13;
    for (int r=4; r<=10; r++){
        board[GET(r, col)] = ALIVE;
    }
    for (int r=8; r>=4 && col <=17; r--){
        board[GET(r, col++)] = ALIVE;
    }
    for (int r=10; r>=6 && col >=13; r--){
        board[GET(r, --col)] = ALIVE;
    }
}


static void place_block(char *grid, int r, int c) {
    grid[GET(r,     c    )] = ALIVE;
    grid[GET(r,     c + 1)] = ALIVE;
    grid[GET(r + 1, c    )] = ALIVE;
    grid[GET(r + 1, c + 1)] = ALIVE;
}

static void place_blinker_h(char *grid, int r, int c) {
    grid[GET(r, c    )] = ALIVE;
    grid[GET(r, c + 1)] = ALIVE;
    grid[GET(r, c + 2)] = ALIVE;
}

static void place_blinker_v(char *grid, int r, int c) {
    grid[GET(r,     c)] = ALIVE;
    grid[GET(r + 1, c)] = ALIVE;
    grid[GET(r + 2, c)] = ALIVE;
}

void generate_KLZ(char *grid) {
    int top = 4; // rows 4..11

    // --- K (cols 2..9) ---
    int k = 2;
    place_block(grid, top + 0, k + 0);
    place_block(grid, top + 3, k + 0);
    place_block(grid, top + 6, k + 0);
    place_block(grid, top + 0, k + 6);
    place_block(grid, top + 3, k + 3);
    place_block(grid, top + 6, k + 6);
    // 1-cell outer left line
    grid[GET(top + 2, k)] = ALIVE;
    grid[GET(top + 5, k)] = ALIVE;

    // --- L (cols 12..19) ---
    int l = 12;
    place_block(grid, top + 0, l + 0);
    place_block(grid, top + 3, l + 0);
    place_block(grid, top + 6, l + 0);
    place_block(grid, top + 6, l + 3);
    place_block(grid, top + 6, l + 6);
    // 1-cell outer left line
    grid[GET(top + 2, l)] = ALIVE;
    grid[GET(top + 5, l)] = ALIVE;
    // 1-cell outer bottom line
    grid[GET(top + 7, l + 2)] = ALIVE;
    grid[GET(top + 7, l + 5)] = ALIVE;

    // --- Z (cols 22..29) ---
    int z = 22;
    place_block(grid, top + 0, z + 0);
    place_block(grid, top + 0, z + 3);
    place_block(grid, top + 0, z + 6);
    place_block(grid, top + 3, z + 3);
    place_block(grid, top + 6, z + 0);
    place_block(grid, top + 6, z + 3);
    place_block(grid, top + 6, z + 6);
    // 1-cell outer top line
    grid[GET(top + 0, z + 2)] = ALIVE;
    grid[GET(top + 0, z + 5)] = ALIVE;
    // 1-cell outer bottom line
    grid[GET(top + 7, z + 2)] = ALIVE;
    grid[GET(top + 7, z + 5)] = ALIVE;
    
    grid[GET(6, 27)] = ALIVE;
    grid[GET(9, 24)] = ALIVE;
    
    grid[GET(6, 7)] = ALIVE;
    grid[GET(9, 7)] = ALIVE;
}