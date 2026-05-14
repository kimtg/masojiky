
#include <stdio.h>

void put_char(c)
int c;
{
        putchar(c);
        fflush(stdout);
}

/* ------------- set the cursor position -------------- */
void cursor(x,y)
int x, y;
{
        printf("\033[%02d;%02dH",y+1, x+1);
        fflush(stdout);
}

