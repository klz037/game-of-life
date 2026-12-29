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

