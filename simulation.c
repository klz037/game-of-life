#include "user.h"
#include "gameboard.h"
#include <windows.h>
#include <stdio.h>
#include <stdbool.h>


int main(void){

    char grid1[HEIGHT * WIDTH] = {0}; // stack arrays max: ~1000 chars < 1048576 1mb limit for Windows
    char grid2[HEIGHT * WIDTH] = {0};
    char *current = grid1;
    char *next_state = grid2; // temp buffer

    printf("\x1b[2J\x1b[1;32m\x1b[?25l");

    init_grid(current);
    generate_KLZ(current);
    render_grid(current);
    Sleep(5000);
      
    int gen = 0;
    while (true){
        int alive_cells = get_next_state(current, next_state);
        char *temp = current;
        current = next_state;
        next_state = temp;

        if (alive_cells == 0){
            printf("\n Generation: %d", gen);
            printf("\n All cells have died.\n");
            break;
        }

        printf("\x1b[H");
        render_grid(current);
        Sleep(250);
    }
   
    printf("\x1b[0m");
}
