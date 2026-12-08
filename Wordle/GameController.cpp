#include "GameController.h"
//el file da byrbt kolo m3 b3d w bynade all of our DS 
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <chrono>
#include <thread>//both for sleeping 
using namespace std;

//constructor
GameController::GameController(const string& wordsFile,const string& leaderboardFile)
    :wordsFilePath(wordsFile),
    leaderboardFilePath(leaderboardFile),
    currentUsername("Player"), //placeholder untill .run()
    secretWord(""),
    status(GameStatus::PLAYING),
    hintsUsed(0) {
}
//deconstructor
GameController::~GameController() {
    //nothing to delete since each ds does it
}
//loads the words and leaderboard if everything works returns true to main
bool GameController::initialize() {
    if (!loadDictionary()) return false;
    loadLeaderboard();
    return true;
}

//main menu
void GameController::run() {
    promptUsername();
    bool running = true;
    string ch;
    while (running) {
        drawMainMenu();
        getline(cin, ch);

        if (ch == "1") playRound();
        else if (ch == "2") showLeaderboard();
        else if (ch == "3") showPlayerRank();
        else if (ch == "4") promptUsername();
        else if (ch == "5") { 
            saveLeaderboard();
            cout << "Thank you for playing GOODBYE!!\n";
            running = false;
        }
        else {
            cout << "WRONG INPUT!\n";
            this_thread::sleep_for(chrono::milliseconds(1200)); //pauses screen before clearing
        }
        
    }
}

bool GameController::loadDictionary() {
    ifstream file(wordsFilePath);
    if (!file.is_open()) return false; //so no crash in initilize
    string line;
    while (getline(file, line)) {
      string word=  normalizeInput(line);//this function just makes it lowercase and removes any spaces or hidden chars
        dictionary.insert(word);
        hintTrie.insert(word);
        wordList.push_back(word);
    }
    file.close();
    return true;
}

bool GameController::loadLeaderboard() {
    ifstream file(leaderboardFilePath);
    if (!file.is_open()) return true; //leaderboard m4 lazm y exist
    string username; int score;
    while (file >> username >> score) leaderboard.insertOrUpdate(username, score);
    file.close();
    return !wordList.empty();
}

bool GameController::saveLeaderboard() const { //we only read and don't modify vars of gc
    ofstream file(leaderboardFilePath);
    if (!file.is_open())return false;
    vector<PlayerRecord> plyrs=leaderboard.getAllPlayers();
    for (const auto& p : plyrs) 
        file << p.username << " " << p.score << "\n";
    
    file.close();
    return true;
}

void GameController::resetRound() {
    board.clear();
    currentClues.reset(); //current clues for trie reset in models.h js clears
    secretWord = pickRandomWord();
    status = GameStatus::PLAYING; //enum
    hintsUsed = 0;
}

string GameController::pickRandomWord() const {
    return wordList[rand() % wordList.size()];
}

void GameController::playRound() {
    resetRound();
    
    while (status == GameStatus::PLAYING) {
        clearScreen();
        drawBoard();
        cout << "Please Type a 5 Letter Word or Ask For A Hint by typing \"hint\"!\n";
        string input;
        getline(cin, input);
        input = normalizeInput(input);
        if (input == "hint") {
            handleHintRequest();
            continue;
        }
        if (!isValidWordFormat(input)) {
            cout << "INVALID WORD FORMAT!\n";
            this_thread::sleep_for(chrono::milliseconds(1200)); //pauses screen before clearing
        }
        else if (!dictionary.contains(input)) {
            cout << "NOT A WORD!\n";
            this_thread::sleep_for(chrono::milliseconds(1200)); //pauses screen before clearing
        }
        else  handleGuess(input);
    }
    finishRound();
}

void GameController::handleGuess(const string& guess) {
    auto colors = dictionary.evaluateGuess(guess, secretWord); //sends to hashmap
    board.emplace_back(guess, colors);//emplace just adds it to the vector without making a temp copy then copying it into the vector.
    updateClues(guess, colors);
    if (guess == secretWord) status = GameStatus::WON;
    else if (board.size() >= MAX_ATTEMPTS) status= GameStatus::LOST;    
}

void GameController::handleHintRequest() {
    // TODO:
    // 1. Get matching words from Nour's Trie:
    //    vector<string> matches = hintTrie.getMatchingWords(currentClues);
    // 2. Get top 5 hints from Ismail's MaxHeap:
    //    vector<string> top5 = hintHeap.getTopHints(matches, TOP_HINTS_COUNT);
    // 3. Increment hintsUsed++.
    // 4. Display hints using drawHints(top5) and pause so the user can read them.
}

void GameController::finishRound() {
    // TODO:
    // 1. Call clearScreen() and drawBoard() to show the final board.
    // 2. If status == GameStatus::WON:
    //    - Calculate points using calculateScore(board.size(), hintsUsed).
    //    - Update Ali's AVL Tree: leaderboard.insertOrUpdate(currentUsername, points);
    //    - Save immediately: saveLeaderboard();
    //    Else (LOST):
    //    - Reveal secretWord to the player.
    // 3. Show player's rank using leaderboard.getPlayerRank(currentUsername).
    // 4. Print Top 10 using leaderboard.printTop10() and wait for Enter.
}

// ============================================================================
// Clue & Score Logic
// ============================================================================
void GameController::updateClues(
    const string& guess,
    const array<TileColor, WORD_LENGTH>& colors) {
    // TODO:
    // Track duplicate counts within this single guess:
    //   int nonGrayCount[ALPHABET_SIZE] = {0};
    //   bool hasGray[ALPHABET_SIZE] = {false};
    //
    // 1. Loop i from 0 to WORD_LENGTH - 1:
    //    - int idx = guess[i] - 'a';
    //    - If colors[i] == TileColor::GREEN:
    //        currentClues.fixedPos[i] = guess[i];
    //        nonGrayCount[idx]++;
    //    - Else if colors[i] == TileColor::YELLOW:
    //        currentClues.forbiddenPos[i][idx] = true;
    //        nonGrayCount[idx]++;
    //    - Else if colors[i] == TileColor::GRAY:
    //        currentClues.forbiddenPos[i][idx] = true;
    //        hasGray[idx] = true;
    //
    // 2. Loop c from 0 to ALPHABET_SIZE - 1:
    //    - currentClues.minCount[c] = max(currentClues.minCount[c], nonGrayCount[c]);
    //    - If hasGray[c] is true, lock maxCount[c] = min(currentClues.maxCount[c], nonGrayCount[c]);
}

int GameController::calculateScore(int attemptsUsed, int hintsCount) const {
    // TODO:
    // Example formula:
    //   int score = (MAX_ATTEMPTS + 1 - attemptsUsed) * 100 - (hintsCount * 25);
    //   return max(50, score);
    return 0;
}

// ============================================================================
// Input Validation Helpers
// ============================================================================
string GameController::normalizeInput(const string& raw) const {
    // TODO:
    // Strip whitespace (' ', '\r', '\n', '\t') and convert every char to lowercase
    // using tolower. Return the cleaned string.
    return "";
}

bool GameController::isValidWordFormat(const string& word) const {
    // TODO:
    // 1. Check word.size() == WORD_LENGTH.
    // 2. Check every char is between 'a' and 'z'.
    // 3. Return true if valid, false otherwise.
    return false;
}

void GameController::promptUsername() {
    // TODO:
    // Ask the user to enter a username (reject empty names or names with spaces
    // so leaderboard.txt stays easy to parse with >>), then save to currentUsername.
}

// ============================================================================
// Console UI / Rendering
// ============================================================================
void GameController::clearScreen() const {
    // TODO:
    // Clear the terminal screen (#ifdef _WIN32 -> system("cls"), else system("clear")).
}

void GameController::drawMainMenu() const {
    // TODO:
    // Call clearScreen(), display currentUsername, and print options 1-5:
    // 1. Play New Game | 2. Top 10 Leaderboard | 3. Check My Rank | 4. Switch Player | 5. Save & Exit
}

void GameController::printColoredTile(char ch, TileColor color) const {
    // TODO:
    // Convert ch to uppercase and print with ANSI background colors:
    // - GREEN:  "\033[1;37;42m " << upper << " \033[0m "
    // - YELLOW: "\033[1;37;43m " << upper << " \033[0m "
    // - GRAY:   "\033[1;37;100m " << upper << " \033[0m "
    // - EMPTY:  "[   ] "
}

void GameController::drawBoard() const {
    // TODO:
    // Loop row from 0 to MAX_ATTEMPTS - 1:
    // - If row < board.size(): print each letter using printColoredTile(word[col], colors[col])
    // - Else: print 5 empty tiles using printColoredTile(' ', TileColor::EMPTY)
}

void GameController::drawHints(const vector<string>& hints) const {
    // TODO:
    // Print each hint word in uppercase (or "No matching words found!" if empty).
}

void GameController::showLeaderboard() const {
    // TODO:
    // Call clearScreen(), call leaderboard.printTop10(), and wait for Enter.
}

void GameController::showPlayerRank() const {
    // TODO:
    // Call clearScreen(), call leaderboard.getPlayerRank(currentUsername),
    // print their rank (or say not ranked yet if -1), and wait for Enter.
}