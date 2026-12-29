#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define HEIGHT 16
#define WIDTH 32

#define BG '.'
#define CELL 254

enum STATE { DEAD = 0, ALIVE = 1};
typedef enum STATE State;
// 0: dead, 1: alive - 1byte = 8 bits < 2^7

char grid1[HEIGHT * WIDTH] = {0}; // stack arrays max: ~1000 chars < 1048576 1mb limit for Windows
char grid2[HEIGHT * WIDTH] = {0};
char *current = grid1;
char *next_state = grid2; // temp buffer

#define GET(r, c) ((r)*WIDTH + (c))

void render_grid(){
    //int alive = 0;

    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            if (current[GET(i, j)] == ALIVE){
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

void init_grid(){
    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            current[GET(i, j)] = DEAD;
        }
    }
}

int num_alive(){}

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
void get_next_state(const char *current, char *next_state){
    // compiler prevent mutation of current
    // swap pointers when done
    // switch (num_alive on neighbors for cell)
    for (int r=0; r<HEIGHT; r++){
        for (int c=0; c<WIDTH; c++){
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
}


int main(void){
    init_grid();
    current[GET(3, 2)] = ALIVE;
    current[GET(4, 3)] = ALIVE;
    current[GET(3, 4)] = ALIVE;
    current[GET(2, 4)] = ALIVE;
    current[GET(4, 4)] = ALIVE;

    printf("\x1b[2J\x1b[1;32m\x1b[?25l");
    for (int i=0; i<20; i++){
        printf("\x1b[H");
        render_grid();
        Sleep(250); //ms 

        get_next_state(current, next_state);
        char *temp = current;
        current = next_state;
        next_state = temp; // only need the memory address space
    }
   
    printf("\x1b[0m");
}