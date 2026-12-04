#include "GameController.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>

// ============================================================================
// Constructor & Destructor
// ============================================================================
GameController::GameController(const std::string& wordsFile,
                               const std::string& leaderboardFile)
    : wordsFilePath(wordsFile),
      leaderboardFilePath(leaderboardFile),
      currentUsername("Player"),
      secretWord(""),
      status(GameStatus::PLAYING),
      hintsUsed(0) {}

GameController::~GameController() {
    // Nothing dynamic to delete here (each DS cleans up its own memory)
}

// ============================================================================
// Initialization & Main Menu Loop
// ============================================================================
bool GameController::initialize() {
    // TODO:
    // 1. Call loadDictionary(). If it returns false, return false.
    // 2. Call loadLeaderboard().
    // 3. Return true.
    return false;
}

void GameController::run() {
    // TODO:
    // 1. Call promptUsername() so the player sets their name first.
    // 2. Start a while loop that keeps running until the user picks Exit:
    //    - Call drawMainMenu()
    //    - Read user input with std::getline(std::cin, choice)
    //    - Option 1: call playRound()
    //    - Option 2: call showLeaderboard()
    //    - Option 3: call showPlayerRank()
    //    - Option 4: call promptUsername() (switch player)
    //    - Option 5: call saveLeaderboard() and exit the loop
}

// ============================================================================
// File Manager Helpers
// ============================================================================
bool GameController::loadDictionary() {
    // TODO:
    // 1. Open wordsFilePath using std::ifstream. If !file.is_open(), return false.
    // 2. Clear wordList, dictionary, and hintTrie before loading.
    // 3. Read line by line with std::getline:
    //    - Clean the word using normalizeInput(line)
    //    - Check isValidWordFormat(word) AND !dictionary.contains(word)
    //    - Insert into dictionary.insert(word), hintTrie.insert(word), and wordList.push_back(word)
    // 4. Close file and return !wordList.empty().
    return false;
}

bool GameController::loadLeaderboard() {
    // TODO:
    // 1. Open leaderboardFilePath using std::ifstream.
    //    (If the file doesn't exist yet on first launch, just return true.)
    // 2. Clear leaderboard, then read pairs: while (file >> username >> score)
    //    - Call leaderboard.insertOrUpdate(username, score)
    // 3. Close file and return true.
    return true;
}

bool GameController::saveLeaderboard() const {
    // TODO:
    // 1. Open leaderboardFilePath using std::ofstream. If !file.is_open(), return false.
    // 2. Fetch all players: std::vector<PlayerRecord> players = leaderboard.getAllPlayers();
    // 3. Loop through players and write: file << rec.username << " " << rec.score << "\n";
    // 4. Close file and return true.
    return false;
}

// ============================================================================
// Round Management
// ============================================================================
void GameController::resetRound() {
    // TODO:
    // 1. Clear the board vector (board.clear()).
    // 2. Reset clues (currentClues.reset()).
    // 3. Pick a new secret word: secretWord = pickRandomWord().
    // 4. Set status = GameStatus::PLAYING and hintsUsed = 0.
}

std::string GameController::pickRandomWord() const {
    // TODO:
    // 1. If wordList is empty, return "crane" as a fallback.
    // 2. Generate a random index: int idx = std::rand() % wordList.size();
    // 3. Return wordList[idx].
    return "";
}

void GameController::playRound() {
    // TODO:
    // 1. Call resetRound().
    // 2. Loop while (status == GameStatus::PLAYING):
    //    - Call clearScreen() and drawBoard().
    //    - Read player input with std::getline and normalize it with normalizeInput().
    //    - If input == "hint": call handleHintRequest() and continue.
    //    - If !isValidWordFormat(input): show error message and continue.
    //    - If !dictionary.contains(input): tell player word isn't in dictionary and continue.
    //    - Otherwise, call handleGuess(input).
    // 3. Once loop ends (WON or LOST), call finishRound().
}

void GameController::handleGuess(const std::string& guess) {
    // TODO:
    // 1. Get tile colors from Mo5tar's HashTable:
    //    auto colors = dictionary.evaluateGuess(guess, secretWord);
    // 2. Add this row to the board: board.emplace_back(guess, colors);
    // 3. Update active clues: updateClues(guess, colors);
    // 4. Check win/loss:
    //    - If guess == secretWord -> status = GameStatus::WON;
    //    - Else if board.size() >= MAX_ATTEMPTS -> status = GameStatus::LOST;
}

void GameController::handleHintRequest() {
    // TODO:
    // 1. Get matching words from Nour's Trie:
    //    std::vector<std::string> matches = hintTrie.getMatchingWords(currentClues);
    // 2. Get top 5 hints from Ismail's MaxHeap:
    //    std::vector<std::string> top5 = hintHeap.getTopHints(matches, TOP_HINTS_COUNT);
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
    const std::string& guess,
    const std::array<TileColor, WORD_LENGTH>& colors) {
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
    //    - currentClues.minCount[c] = std::max(currentClues.minCount[c], nonGrayCount[c]);
    //    - If hasGray[c] is true, lock maxCount[c] = std::min(currentClues.maxCount[c], nonGrayCount[c]);
}

int GameController::calculateScore(int attemptsUsed, int hintsCount) const {
    // TODO:
    // Example formula:
    //   int score = (MAX_ATTEMPTS + 1 - attemptsUsed) * 100 - (hintsCount * 25);
    //   return std::max(50, score);
    return 0;
}

// ============================================================================
// Input Validation Helpers
// ============================================================================
std::string GameController::normalizeInput(const std::string& raw) const {
    // TODO:
    // Strip whitespace (' ', '\r', '\n', '\t') and convert every char to lowercase
    // using std::tolower. Return the cleaned string.
    return "";
}

bool GameController::isValidWordFormat(const std::string& word) const {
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

void GameController::drawHints(const std::vector<std::string>& hints) const {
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