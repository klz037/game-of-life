#include "gameboard.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "user.h"

// 0: dead, 1: alive - 1byte = 8 bits < 2^7

void render_grid(const char *board){
    //int alive = 0;

    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            if (board[GET(i, j)] == ALIVE){
                //alive++;
                printf(" %c ", CELL);
            } else {
                printf(" %c ", BG);
            }
        }
        printf("\n");
    }
    //printf("Alive: %d", alive);
}

void init_grid(char *board){
    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            board[GET(i, j)] = DEAD;
        }
    }
}

//int num_alive(){}

int count_neighbors(const char* current, int row, int col){
    // wrap bounds as torus
    //safety
    if (!(0 <= row && row < HEIGHT)) fprintf(stderr, "Invalid cell.");
    if (!(0 <= col && col < WIDTH)) fprintf(stderr, "Invalid cell.");

    int count = 0;
    for (int dh=-1; dh<=1; dh++){
        for (int dv=-1; dv<=1; dv++){
            if (dv ==0 && dh ==0) continue; //skip cell itself
            // wrap bounds as torus
            // Turing Complete only if infinite board
            int r = (row + dh + HEIGHT) % HEIGHT;
            int c = (col + dv + WIDTH) % WIDTH;
            if (current[GET(r, c)] == ALIVE){
                count++;
            }
        }
    }
    return count;
}

// double buffering:
int get_next_state(const char *current, char *next_state){
    // compiler prevent mutation of current
    // swap pointers when done
    // switch (num_alive on neighbors for cell)
    int  num_cells_alive = 0;
    for (int r=0; r<HEIGHT; r++){
        for (int c=0; c<WIDTH; c++){
            if (current[GET(r, c)] == ALIVE){
                num_cells_alive++;
            }

            int alive = count_neighbors(current, r, c); //uncorrupted for next_state

            switch(alive){
                case 2:
                    next_state[GET(r, c)] = current[GET(r,c)];
                    break;
                case 3:
                    next_state[GET(r,c)] = ALIVE;
                    break;
                default:
                    next_state[GET(r,c)] = DEAD;
                    break;
            }
        }
    }
    /*
    char *temp = current;
    current = next_state;
    next_state = temp; // only need the memory address space
    only swaps local copies */
    return num_cells_alive;
}

