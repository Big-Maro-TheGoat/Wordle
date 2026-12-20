#pragma once

#include <array>
#include <string>

using namespace std;

// Constants
const int WORD_LENGTH = 5;
const int MAX_ATTEMPTS = 6;
const int ALPHABET_SIZE = 26;
const int TOP_HINTS_COUNT = 5;
const int TOP_LEADERBOARD_COUNT = 10;

// Scoring & Hint Penalty Constants
const int HINT_BASE_PENALTY = 75;
const int HINT_PENALTY_STEP = 25; 
const int MIN_WIN_SCORE = 50;

enum class TileColor {
    EMPTY,
    GRAY,
    YELLOW,
    GREEN
};

enum class ColorblindMode {
    STANDARD,
    RED_GREEN,   // Protanopia & Deuteranopia (Orange / Sky Blue)
    BLUE_YELLOW, // Tritanopia (Teal / Magenta)
    MONOCHROME   // Achromatopsia / High Contrast
};

struct GuessRow { // single row
    string word;
    array<TileColor, WORD_LENGTH> colors; // array that holds length 5 and has a color.

    GuessRow() : word("") { // def constructor which makes row empty color
        colors.fill(TileColor::EMPTY);
    }

    GuessRow(const string& w, const array<TileColor, WORD_LENGTH>& c) // parametrized with user guess
        : word(w), colors(c) {
    }
};

// clues passed to trie (nour)
struct ClueState {
    array<char, WORD_LENGTH> fixedPos; // tracks green letters
    bool forbiddenPos[WORD_LENGTH][ALPHABET_SIZE]; // 2d boolean grid tracking which letter is banned at what position
    array<int, ALPHABET_SIZE> minCount; // the least amount of times a letter appears
    array<int, ALPHABET_SIZE> maxCount; // the maximum amount of times a letter appears

    ClueState() {
        reset(); // ensures no garbage and uninitialized values exist on creation.
    }

    void reset() { // resets everything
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
    string word; // stores words sent by nour's tree
    double score; // gives it a score based on letter freq (more distinct is better cuz it eliminates more letters)

    ScoredWord() : word(""), score(0.0) {} // def empty construct
    ScoredWord(const string& w, double s) : word(w), score(s) {} // parametrized
};

// for ali avl leaderboard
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