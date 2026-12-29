#ifndef GAMEBOARD_H
#define GAMEBOARD_H


void init_grid(char *board);
void render_grid(const char *board);
int count_neighbors(const char *current, int row, int col);
void get_next_state(const char *current, char *next_state);

#endif