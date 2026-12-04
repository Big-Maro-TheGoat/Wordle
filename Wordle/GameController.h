#pragma once

#include <string>
#include <vector>

#include "Models.h"
#include "HashTable.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "AVLTree.h"

class GameController {
private:
    // 4 Core Data Structures
    HashTable dictionary;
    Trie hintTrie;
    MaxHeap hintHeap;
    AVLTree leaderboard;

    // Word list kept for O(1) random secret word selection
    std::vector<std::string> wordList;

    // File Paths
    std::string wordsFilePath;
    std::string leaderboardFilePath;

    // Active Session & Round State
    std::string currentUsername;
    std::string secretWord;
    std::vector<GuessRow> board;
    ClueState currentClues;
    GameStatus status;
    int hintsUsed;

    // --- File Manager Helpers ---
    bool loadDictionary();
    bool loadLeaderboard();
    bool saveLeaderboard() const;

    // --- Round Management ---
    void resetRound();
    std::string pickRandomWord() const;
    void playRound();
    void handleGuess(const std::string& guess);
    void handleHintRequest();
    void finishRound();

    // --- Clue & Score Logic ---
    void updateClues(const std::string& guess,
                     const std::array<TileColor, WORD_LENGTH>& colors);
    int calculateScore(int attemptsUsed, int hintsCount) const;

    // --- Input Validation Helpers ---
    std::string normalizeInput(const std::string& raw) const;
    bool isValidWordFormat(const std::string& word) const;
    void promptUsername();

    // --- Console UI / Rendering ---
    void clearScreen() const;
    void drawMainMenu() const;
    void drawBoard() const;
    void printColoredTile(char ch, TileColor color) const;
    void drawHints(const std::vector<std::string>& hints) const;
    void showLeaderboard() const;
    void showPlayerRank() const;

public:
    GameController(const std::string& wordsFile = "words.txt",
                   const std::string& leaderboardFile = "leaderboard.txt");
    ~GameController();

    // Loads words.txt and leaderboard.txt into all data structures
    bool initialize();

    // Starts the main menu loop until the user exits
    void run();
};