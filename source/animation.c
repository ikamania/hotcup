#include "animation.h"
#include <stdio.h>

void clear_terminal(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}

void display_coffee(void)
{
    FILE *file = fopen("assets/coffee.txt", "r");

    if (file == NULL) {
        perror("Could not open coffee.txt");
        return;
    }

    int c;

    while ((c = fgetc(file)) != EOF) {
        putchar(c);
    }

    fclose(file);
}
