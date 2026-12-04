#pragma once
//el file dal el lamem kolo
using namespace std;
#include <string>
#include <vector>

#include "Models.h"
#include "HashTable.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "AVLTree.h"

class GameController {
private:
    // el 2rb3a DS bnst5dmhom
    HashTable dictionary; //mo5tar
    Trie hintTrie; //nour
    MaxHeap hintHeap; //ismail
    AVLTree leaderboard;//ali

    // selects random word in O(1)
    vector<string> wordList;

    // File Paths
    string wordsFilePath;
    string leaderboardFilePath;

    // Round state
    string currentUsername;
    string secretWord;
    vector<GuessRow> board;
    ClueState currentClues;
    GameStatus status;
    int hintsUsed;

    bool loadDictionary(); 
    bool loadLeaderboard(); 
    bool saveLeaderboard() const;

    void resetRound();
    string pickRandomWord() const;
    void playRound();
    void handleGuess(const string& guess);
    void handleHintRequest();
    void finishRound();

    void updateClues(const string& guess,
        const array<TileColor, WORD_LENGTH>& colors);
    int calculateScore(int attemptsUsed, int hintsCount) const;

  
    string normalizeInput(const string& raw) const;
    bool isValidWordFormat(const string& word) const;
    void promptUsername();

    // for console
    void clearScreen() const;
    void drawMainMenu() const;
    void drawBoard() const;
    void printColoredTile(char ch, TileColor color) const;
    void drawHints(const vector<string>& hints) const;
    void showLeaderboard() const;
    void showPlayerRank() const;

public:
    GameController(const string& wordsFile = "words.txt",
        const string& leaderboardFile = "leaderboard.txt");
    ~GameController();

    // Loads words.txt and leaderboard.txt into all data structures
    bool initialize();

    // Starts the main menu loop until the user exits
    void run();
};