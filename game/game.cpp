//
// Created by Michael Cheng on 26/8/2025.
//

#include "game.h"


void init_game() {
    snake.init(UP);
    foodController.init_food();
}

void check_food_collision() {
    if (foodController.is_collied_with_food(snake.snakeBody[0])) {
        // Increase score
        gameState.score += 1;
        // Increase snake length
        snake.increase_length(1);
        // Remove the food
        for (int i=0;i<foodController.foods.size();++i) {
            if (foodController.foods[i].position == snake.snakeBody[0]) {
                foodController.foods.erase(foodController.foods.begin() + i);
                break;
            }
        }

        foodController.spawn_food();
    }
}

void game_tick_elapse() {
    // Move snake
    snake.move();

    if (gameState.is_game_over) {
        return;
    }

    check_food_collision();
}

void update_game_board() {
    // Clear the board
    for (auto & row : board) {
        for (auto & cell : row) {
            cell = EMPTY;
        }
    }

    // Draw the snake
    for (int i=0;i<snake.length;++i) {
        Position pos = snake.snakeBody[i];
        board[pos.second][pos.first] = SNAKE;
    }

    // Draw the food
    for (auto [position, score] : foodController.foods) {
        board[position.second][position.first] = FOOD;
    }
}

