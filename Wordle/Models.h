#pragma once

#include <array>
#include <string>

// Global Constants
constexpr int WORD_LENGTH = 5;
constexpr int MAX_ATTEMPTS = 6;
constexpr int ALPHABET_SIZE = 26;
constexpr int TOP_HINTS_COUNT = 5;
constexpr int TOP_LEADERBOARD_COUNT = 10;

// Tile Colors
enum class TileColor {
    EMPTY,
    GRAY,    // Not in word (or extra duplicate)
    YELLOW,  // In word, wrong spot
    GREEN    // In word, exact spot
};

// One row on the 6x5 board
struct GuessRow {
    std::string word;
    std::array<TileColor, WORD_LENGTH> colors;

    GuessRow() : word("") {
        colors.fill(TileColor::EMPTY);
    }

    GuessRow(const std::string& w, const std::array<TileColor, WORD_LENGTH>& c)
        : word(w), colors(c) {}
};

// Accumulated clues passed to Nour's Trie
struct ClueState {
    std::array<char, WORD_LENGTH> fixedPos;
    bool forbiddenPos[WORD_LENGTH][ALPHABET_SIZE];
    std::array<int, ALPHABET_SIZE> minCount;
    std::array<int, ALPHABET_SIZE> maxCount;

    ClueState() {
        reset();
    }

    void reset() {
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

// Word + score item for Ismail's Max-Heap
struct ScoredWord {
    std::string word;
    double score;

    ScoredWord() : word(""), score(0.0) {}
    ScoredWord(const std::string& w, double s) : word(w), score(s) {}
};

// Player entry for Ali's AVL Tree & leaderboard.txt
struct PlayerRecord {
    std::string username;
    int score;

    PlayerRecord() : username(""), score(0) {}
    PlayerRecord(const std::string& name, int pts) : username(name), score(pts) {}
};

enum class GameStatus {
    PLAYING,
    WON,
    LOST
};