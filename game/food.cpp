//
// Created by Michael Cheng on 27/8/2025.
//

#include "game.h"
#include "random"

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> distributionX(0, WIDTH - 1);
std::uniform_int_distribution<> distributionY(0, HEIGHT - 1);


bool FoodController::is_collied_with_food(Position &pos) const {
    for (auto [position, score] : foods) {
        if (position == pos) {
            return true;
        }
    }

    return false;
}

void FoodController::init_food() {
    for (int i=0;i<NO_OF_FOOD;++i) {
        spawn_food();
    }
}

void FoodController::spawn_food() {
    Food food;
    do {
        food.position = {distributionX(gen), distributionY(gen)};
    } while (
        snake.is_occupied(food.position) ||
        is_collied_with_food(food.position)
    );

    food.score = 1; // Each food gives 1 point
    foods.push_back(food);
}
