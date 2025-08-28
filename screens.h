//
// Created by Michael Cheng on 26/8/2025.
//

#ifndef SCREENS_H
#define SCREENS_H

#define FRUIT_ATTR 1
#define SNAKE_ATTR 2

#define RESET "\033[0m"
#include "define.h"


enum BoardCell {
    EMPTY = 0,
    SNAKE = 1,
    FOOD = 2
};

void init_color();
void drawTopBar();
void drawTitleScreen();
void render_board();

inline BoardCell board[HEIGHT][WIDTH];

#endif //SCREENS_H
