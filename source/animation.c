#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "animation.h"

#define STEAM_COUNT 30

#define CUP_TOP_PADDING 10
#define STEAM_FREE_AT_Y 3

#define STEAM_START_Y 8
#define STEAM_MIN_X 3
#define STEAM_MAX_X 32

#define STEAM_MAX_AGE 20

#define MAX_ROWS 100
#define MAX_COLS 200

typedef struct {
    int x;
    int y;
    int age;
    int active;
} Steam;

static Steam steam[STEAM_COUNT];

static char coffee[MAX_ROWS][MAX_COLS];
static int coffee_rows;
static int coffee_cols;

static void clear_terminal(void)
{
    printf("\033[2J\033[H");
}

static void load_coffee(void)
{
    FILE *file = fopen("assets/coffee.txt", "r");

    if (file == NULL) {
        perror("Could not open coffee.txt");
        exit(EXIT_FAILURE);
    }

    coffee_rows = 0;
    coffee_cols = 0;

    while (coffee_rows < MAX_ROWS) {
        int col = 0;
        int c;

        while (col < MAX_COLS - 1 && (c = fgetc(file)) != EOF) {
            if (c == '\n')
                break;

            coffee[coffee_rows][col++] = (char)c;
        }

        coffee[coffee_rows][col] = '\0';

        if (col > coffee_cols)
            coffee_cols = col;

        coffee_rows++;

        if (c == EOF)
            break;
    }

    fclose(file);
}

static void display_coffee(void)
{
    for (int i = 0; i < CUP_TOP_PADDING; i++)
        putchar('\n');

    for (int row = 0; row < coffee_rows; row++) {
        printf("%s\n", coffee[row]);
    }
}

static int is_empty(int x, int y)
{
    int coffee_y = y - CUP_TOP_PADDING - 1;
    int coffee_x = x - 1;

    if (coffee_y < 0)
        return 1;

    if (coffee_y >= coffee_rows)
        return 0;

    if (coffee_x < 0 || coffee_x >= MAX_COLS)
        return 0;

    if (coffee_x >= (int)sizeof(coffee[coffee_y]))
        return 1;

    return coffee[coffee_y][coffee_x] == '\0' ||
           coffee[coffee_y][coffee_x] == ' ';
}

static void update_steam(void)
{
    for (int i = 0; i < STEAM_COUNT; i++) {
        if (!steam[i].active)
            continue;

        steam[i].y--;
        steam[i].age++;

        steam[i].x += (rand() % 3) - 1;

        if (steam[i].x < STEAM_MIN_X)
            steam[i].x = STEAM_MIN_X;

        if (steam[i].x > STEAM_MAX_X)
            steam[i].x = STEAM_MAX_X;

        if (steam[i].age >= STEAM_MAX_AGE)
            steam[i].active = 0;
    }
}

static void spawn_steam(void)
{
    for (int i = 0; i < STEAM_COUNT; i++) {
        if (steam[i].active)
            continue;

        if (rand() % 100 >= 10)
            continue;

        int x = STEAM_MIN_X +
                rand() % (STEAM_MAX_X - STEAM_MIN_X + 1);

        int y = CUP_TOP_PADDING + STEAM_START_Y - 1;

        steam[i].active = 1;
        steam[i].age = 0;
        steam[i].x = x;
        steam[i].y = y;
    }
}

static void draw_steam(void)
{
    for (int i = 0; i < STEAM_COUNT; i++) {
        if (!steam[i].active)
            continue;

        if (!is_empty(steam[i].x, steam[i].y) && steam[i].y > STEAM_FREE_AT_Y + CUP_TOP_PADDING)
            continue;

        printf(
            "\033[%d;%dH~",
            steam[i].y,
            steam[i].x
        );
    }
}

void run_app(void)
{
    srand(time(NULL));

    load_coffee();

    while (1) {
        update_steam();
        spawn_steam();

        clear_terminal();

        display_coffee();
        draw_steam();

        fflush(stdout);

        usleep(100000);
    }
}
