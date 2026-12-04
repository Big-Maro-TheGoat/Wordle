#include <cstdlib>
#include <ctime>
#include <iostream>

#include "GameController.h"

int main() {
    // Seed random number generator for secret word selection
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    GameController game("words.txt", "leaderboard.txt");

    if (!game.initialize()) {
        std::cerr << "Error: Failed to load dictionary or initialize game.\n";
        return 1;
    }

    game.run();
    return 0;
}