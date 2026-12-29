#include "user.h"
#include "gameboard.h"
#include <windows.h>
#include <stdio.h>


int main(void){

    char grid1[HEIGHT * WIDTH] = {0}; // stack arrays max: ~1000 chars < 1048576 1mb limit for Windows
    char grid2[HEIGHT * WIDTH] = {0};
    char *current = grid1;
    char *next_state = grid2; // temp buffer


    init_grid(current);
    generate_K(current);
      
    printf("\x1b[2J\x1b[1;32m\x1b[?25l");
    for (int i=0; i<20; i++){
        printf("\x1b[H");
        render_grid(current);
        Sleep(250); //ms 

        get_next_state(current, next_state);
        char *temp = current;
        current = next_state;
        next_state = temp;
    }
   
    printf("\x1b[0m");
}
