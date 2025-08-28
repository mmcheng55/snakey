//
// Created by Michael Cheng on 26/8/2025.
//

#ifndef GAME_H
#define GAME_H
#include "../define.h"
#include <vector>

#include "../screens.h"

typedef std::pair<int, int> Position;

enum SnakeDirection {
    UP, RIGHT, DOWN, LEFT
};

struct GameState {
    int score;
    bool is_game_over;
};

struct Snake {
    int length = 1;
    std::vector<Position> snakeBody;
    SnakeDirection direction; // 0: up, 1: right, 2: down, 3: left

    void init(SnakeDirection direction);
    [[nodiscard]] bool is_occupied(const Position &pos) const;
    [[nodiscard]] Position get_head();

    void move();

    bool is_collide_with_self(Position &pos) const;

    void increase_length(int i);

    static bool is_collide_with_wall(const Position &pos);
};

struct Food {
    Position position;
    int score;
};

struct FoodController {
    std::vector<Food> foods;

    bool is_collied_with_food(Position &pos) const;
    void init_food();
    void spawn_food();
};

inline Snake snake;
inline FoodController foodController;
inline GameState gameState = {0, false};

void init_game();
void game_tick_elapse();
void update_game_board();

#endif //GAME_H
