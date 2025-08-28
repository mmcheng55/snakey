#include <chrono>
#include <iostream>
#include <thread>
#include "define.h"
#include "screens.h"
#include "game/game.h"
#include <unistd.h>
#include <ncurses.h>
#include <clocale>


void handle_input() {
    int c;
    c = getch();

    switch (c) {
        case KEY_UP:
            if (snake.direction != DOWN)
                snake.direction = UP;
            break;
        case KEY_DOWN:
            if (snake.direction != UP)
                snake.direction = DOWN;
            break;
        case KEY_LEFT:
            if (snake.direction != RIGHT)
                snake.direction = LEFT;
            break;
        case KEY_RIGHT:
            if (snake.direction != LEFT)
                snake.direction = RIGHT;
            break;
    }
}

void draw() {
    clear();
    // refresh();
    // drawTopBar();
    render_board();
    // refresh();
}

uint64_t get_time_millisecond() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(
        system_clock::now().time_since_epoch()
    ).count();
}

void init_ncurses() {
    initscr(); // Initialize ncurses
    cbreak();  // Disable line buffering
    noecho();  // Don't echo characters to the screen
    keypad(stdscr, TRUE); // Enable special key codes
    nodelay(stdscr, TRUE);
}

int main() {
    std::thread threadInput(handle_input);

    const int frameDelay = 1000 / FPS;
    uint64_t lastDrawnTime = get_time_millisecond();
    init_game();

    init_ncurses();

    while (true) {
        handle_input();

        if (get_time_millisecond() - lastDrawnTime >= frameDelay) {
            game_tick_elapse();

            if (gameState.is_game_over) {
                clear();
                printw("Game Over! Score: %d\n", gameState.score);

                printw("Press 'q' to quit or any key to restart.\n");

                int c;
                while ((c = getch()) == ERR) {
                    // Wait for user input
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }
                if (c == 'q' || c == 'Q') {
                    break;
                } else {
                    gameState.score = 0;
                    gameState.is_game_over = false;
                    init_game();
                    clear();
                    lastDrawnTime = get_time_millisecond();
                    continue;
                }
            }

            update_game_board();
            draw();
            lastDrawnTime = get_time_millisecond();
        }
    }

    endwin();
}
