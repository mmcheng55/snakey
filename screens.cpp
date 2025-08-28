#include "screens.h"
#include <ncurses.h>
#include <iostream>
#include "define.h"

void init_color() {
    init_pair(FRUIT_ATTR, COLOR_RED, COLOR_BLACK);
    init_pair(SNAKE_ATTR, COLOR_GREEN, COLOR_BLACK);
}

void drawTopBar() {
    printw("SNAKEY Game\n");
}

void render_board() {
    // print the corner
    clear();
    move(1, 0);
    printw("*");
    for (int x = 0; x < WIDTH; ++x) {
        printw("*");
    }
    printw("*\n");

    for (auto &row : board) {
        printw("*");
        for (const auto &cell : row) {
            if (cell == EMPTY) {
                printw(" ");
            } else if (cell == SNAKE) {
                printw("#");
            } else if (cell == FOOD) {
                printw("$");
            }
        }
        printw("*\n");
    }
    // print bottom border
    printw("*");
    for (int x = 0; x < WIDTH; ++x) {
        printw("*");
    }
    printw("*\n");
}

void drawTitleScreen() {

}