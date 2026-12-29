#ifndef USER_H
#define USER_H

#define BG '.'
#define CELL 254

#define HEIGHT 16
#define WIDTH 32
#define GET(r, c) ((r) * WIDTH + (c))

enum STATE { DEAD = 0, ALIVE = 1 };

void generate_K(char *board);
void generate_glider(char *board);
void generate_KLZ(char *grid);

#endif