#include <stdio.h>

#define HEIGHT 8
#define WIDTH 8 

char grid[WIDTH][HEIGHT] = {0}; //stack

void print_sqgrid(char (*grid)[WIDTH], int w){
    for (int i=0; i<w; i++){
        for (int j=0; j<w; j++){
            printf(" %c ", grid[i][j]);
        }
        printf("\n");
    }
}

void init_grid(){
    for (int i=0; i<HEIGHT; i++){
        for (int j=0; j<WIDTH; j++){
            grid[i][j] = '-';
        }
    }
}


int main(void){
    init_grid();
    print_sqgrid(grid, WIDTH);
}