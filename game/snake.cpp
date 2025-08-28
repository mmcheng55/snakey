//
// Created by Michael Cheng on 27/8/2025.
//
#include <iostream>

#include "game.h"

void Snake::init(const SnakeDirection direction) {
    this->direction = direction;
    length = 1;
    snakeBody.emplace_back(WIDTH / 2, HEIGHT / 2);
}

bool Snake::is_occupied(const Position &pos) const {
    for (int i=0;i<length;++i) {
        if (snakeBody[i] == pos) {
            return true;
        }
    }

    return false;
}

Position Snake::get_head() {
    return snakeBody[0];
}

void Snake::move() {
    // deep copy a new head
    auto head = Position(get_head());

    switch (direction) {
        case UP:
            head.second--;
            break;
        case RIGHT:
            head.first++;
            break;
        case DOWN:
            head.second++;
            break;
        case LEFT:
            head.first--;
            break;
    }

    if (is_collide_with_wall(head)) {
        // game over
        gameState.is_game_over = true;
        return;
    }

    // Check if collide with itself
    if (is_collide_with_self(head)) {
        gameState.is_game_over = true;
        return;
    }


    snake.snakeBody.insert(snake.snakeBody.begin(), head);
    if (snake.length > 1) {
        snake.snakeBody.erase(snake.snakeBody.end() - 1);
    }
}

bool Snake::is_collide_with_self(Position &pos) const {
    for (int i=0;i<length;++i) {
        if (snakeBody[i] == pos) {
            return true;
        }
    }

    return false;
}

void Snake::increase_length(int i) {
    for (int j=0;j<i;++j) {
        snakeBody.emplace_back(snakeBody.back());
        length++;
    }
}

bool Snake::is_collide_with_wall(const Position &pos) {
    return
        (pos.first < 0 || pos.second < 0) ||
        (pos.first >= WIDTH || pos.second >= HEIGHT);
}


