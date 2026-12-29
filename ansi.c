#include <stdio.h>

int main(void){
    //x1b esc
    printf("\x1b[1;32mHello");
    printf("\x1b[1;32m");
    printf("\x1b[2J");
    printf(":)");
    char c = 0xFE;
    printf("%c\n", c);
    return 0;
}
