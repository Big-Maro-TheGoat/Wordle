#include <cstdlib>
#include <ctime>
#include <iostream>

#include "GameController.h"
using namespace std;
int main() {
    
   srand(time(0));

    GameController game("words.txt", "leaderboard.txt"); //initilize game using current word and leaderboard
    if (!game.initialize()) {
        cerr << "Error: Could not load words.txt" << endl;
        return 1;
    }
    game.run();
    return 0;
}