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
    int lastRoundScore; // stores points earned on win so GUI can display it
    int lastHintAttempt; // tracks which turn hints were fetched to avoid double penalty
    vector<string> cachedHints; // saves current turn's hints if button is clicked twice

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
    int calculateHintPenalty(int hintsCount) const;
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

    // prevents accidental copying of raw pointers inside the data structures
    GameController(const GameController&) = delete;
    GameController& operator=(const GameController&) = delete;

    // Loads words.txt and leaderboard.txt into all data structures
    bool initialize();

    // Starts the main menu loop until the user exits
    void run();

    // non-blocking GUI actions
    void startNewRound(); // resets board and picks a new word
    GuessResult submitGuess(const string& rawGuess); // validates and plays one guess
    vector<string> requestHints(); // returns top hints without console I/O
    bool setUsername(const string& rawName); // validates and sets player name
    void saveProgress() const; // saves leaderboard on GUI exit

    // read-only getters for the GUI draw loop
    const string& getUsername() const;
    const vector<GuessRow>& getBoard() const;
    GameStatus getStatus() const;
    const string& getSecretWord() const;
    int getHintsUsed() const;
    int getNextHintPenalty() const;
    int getTotalHintPenalty() const;
    int getLastRoundScore() const;
    int getPlayerRank() const;
    vector<PlayerRecord> getTopLeaderboard(int k = TOP_LEADERBOARD_COUNT) const;
};