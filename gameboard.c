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

char grid1[HEIGHT * WIDTH] = {0};
char grid2[HEIGHT * WIDTH] = {0};
char *current = grid1;
char *next_state = grid2;

#define GET(r, c) current[(r)*WIDTH + (c)]

void render_grid(){
    //int alive = 0;

    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            if (GET(i, j) == ALIVE){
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
            GET(i, j) = DEAD;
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
            if (GET(r, c) == ALIVE){
                count++;
            }
        }
    }
    return count;


}

// double buffering:
void get_next_state(const char *current, char *new){
    // compiler prevent mutation of current
    // swap pointers when done
    // switch (num_alive on neighbors for cell)
}


int main(void){
    init_grid();
    current[1] = ALIVE;
    char** p = &current;
    int a = count_neighbors(*p, 0, 0);
    render_grid();
    printf("%d", a);
    //usleep();
}