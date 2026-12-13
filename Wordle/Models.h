#pragma once

#include <array>
#include <string>

using namespace std;

//Constants 
const int WORD_LENGTH = 5;
const int MAX_ATTEMPTS = 6;
const int ALPHABET_SIZE = 26;
const int TOP_HINTS_COUNT = 5;
const int TOP_LEADERBOARD_COUNT = 10;

enum class TileColor {
    EMPTY,
    GRAY,
    YELLOW,
    GREEN
};

struct GuessRow { //single row
    string word;
    array<TileColor, WORD_LENGTH> colors; //array that holds length 5 and has a color.

    GuessRow() : word("") { //def constructor which makes row empty color
        colors.fill(TileColor::EMPTY);
    }

    GuessRow(const string& w, const array<TileColor, WORD_LENGTH>& c) //parametrized with user guees
        : word(w), colors(c) {
    }
};

// clues passed to trie(nour)
struct ClueState {
    array<char, WORD_LENGTH> fixedPos; //tracks green letters
    bool forbiddenPos[WORD_LENGTH][ALPHABET_SIZE]; //2d boolean grid tracking which letter is banned at what postion
    array<int, ALPHABET_SIZE> minCount; //the least amount of times a letter appears
    array<int, ALPHABET_SIZE> maxCount; //the maximum amount of times a letter appears

    ClueState() {
        reset(); //ensures no garbage and unitnizalized values exist on creation.
    }

    void reset() { //resets everythingg
        fixedPos.fill('\0');
        for (int i = 0; i < WORD_LENGTH; ++i) {
            for (int c = 0; c < ALPHABET_SIZE; ++c) {
                forbiddenPos[i][c] = false;
            }
        }
        minCount.fill(0);
        maxCount.fill(WORD_LENGTH);
    }
};

// Word and score item for ismail
struct ScoredWord {
    string word; //stores words sent by nour's tree
    double score;//gives it a score based on letter freq (more distinct is better cuz it eliminates more letters)

    ScoredWord() : word(""), score(0.0) {} //def empty construct
    ScoredWord(const string& w, double s) : word(w), score(s) {} //parametrized
};

// for ali avl leaderboardd
struct PlayerRecord {
    string username;
    int score;

    PlayerRecord() : username(""), score(0) {}
    PlayerRecord(const string& name, int pts) : username(name), score(pts) {}
};

enum class GameStatus {
    PLAYING,
    WON,
    LOST
};

// tells the GUI if a submitted guess was valid or why it failed
enum class GuessResult {
    ACCEPTED,
    INVALID_FORMAT,
    NOT_IN_DICTIONARY,
    GAME_OVER
};