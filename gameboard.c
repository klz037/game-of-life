#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define HEIGHT 8
#define WIDTH 8 

#define BG '-'
#define CELL '*'

enum STATE { DEAD = 0, ALIVE = 1};
typedef enum STATE State;
// 0: dead, 1: alive - 1byte = 8 bits < 2^7

// stack
char grid[HEIGHT][WIDTH] = {0}; //default enum1 DEAD

void render_sqgrid(){
    //int alive = 0;

    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            if (grid[i][j] == ALIVE){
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
            grid[i][j] = DEAD;
        }
    }
}

int num_alive(){}

int count_neighbors(){
    // abstraction
    // wrap bounds as torus

}

// double buffering:
void get_next_state(const char *current, char *new){
    // compiler prevent mutation of current
    // swap pointers when done
    // switch (num_alive on neighbors for cell)
}


int main(void){
    init_grid();
    grid[0][0] = ALIVE;
    render_sqgrid();
    //usleep();
}