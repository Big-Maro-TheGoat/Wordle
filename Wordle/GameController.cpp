#include "GameController.h"
//el file da byrbt kolo m3 b3d w bynade all of our DS 
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
using namespace std;

//constructor
GameController::GameController(const string& wordsFile, const string& leaderboardFile)
    :wordsFilePath(wordsFile),
    leaderboardFilePath(leaderboardFile),
    currentUsername("Player"), //placeholder untill .run()
    secretWord(""),
    status(GameStatus::PLAYING),
    hintsUsed(0),
    lastRoundScore(0), // starts at 0 until player wins
    lastHintAttempt(-1) { // -1 means no hint requested yet this round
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

bool GameController::loadDictionary() {
    ifstream file(wordsFilePath);
    if (!file.is_open()) return false; //so no crash in initilize
    string line;
    while (getline(file, line)) {
        string word = normalizeInput(line);//this function just makes it lowercase and removes any spaces or hidden chars
        if (!isValidWordFormat(word)) continue; // skips blank or malformed lines in words.txt
        dictionary.insert(word);
        hintTrie.insert(word);
        wordList.push_back(word);
    }
    file.close();
    return !wordList.empty();
}

bool GameController::loadLeaderboard() {
    ifstream file(leaderboardFilePath);
    if (!file.is_open()) return true; //leaderboard m4 lazm y exist
    string username; int score;
    while (file >> username >> score) leaderboard.insertOrUpdate(username, score);
    file.close();
    return true;
}

bool GameController::saveLeaderboard() const { //we only read and don't modify vars of gc
    ofstream file(leaderboardFilePath);
    if (!file.is_open()) return false;
    vector<PlayerRecord> plyrs = leaderboard.getAllPlayers();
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
    lastRoundScore = 0; // reset previous round's score
    lastHintAttempt = -1; // reset hint tracking for new round
    cachedHints.clear(); // clear old round's hints
}

string GameController::pickRandomWord() const {
    if (wordList.empty()) return ""; // prevents divide-by-zero crash if dictionary is empty
    return wordList[rand() % wordList.size()];
}

void GameController::handleGuess(const string& guess) {
    auto colors = dictionary.evaluateGuess(guess, secretWord); //sends to hashmap
    board.emplace_back(guess, colors);//emplace just adds it to the vector without making a temp copy then copying it into the vector.
    updateClues(guess, colors);
    if (guess == secretWord) {
        status = GameStatus::WON;
        // moved score calculation & saving here so both GUI and console auto-save on win
        lastRoundScore = calculateScore(int(board.size()), hintsUsed);
        leaderboard.insertOrUpdate(currentUsername, lastRoundScore);
        saveLeaderboard();
    }
    else if (board.size() >= MAX_ATTEMPTS) status = GameStatus::LOST;
}

void GameController::updateClues(const string& guess, const array<TileColor, WORD_LENGTH>& colors) {
    //local because on every call we want reval the counts
   //nongray w hasgray 34an lw 3mlna guees w fe kaza duplicate f lw 4elna wa7ed w el tane yellow mn4l4 el letter da mn el trie bta3t nour
    int nonGrayCount[ALPHABET_SIZE] = { 0 }; //updates min count sets min num of times a letter appears
    bool hasGray[ALPHABET_SIZE] = { false }; //maxcount of nongray count when a duplicate tile turns gray 
    for (int i = 0; i < WORD_LENGTH; i++) {
        int idx = guess[i] - 'a'; //converts it to 0-25
        if (colors[i] == TileColor::GREEN) {
            currentClues.fixedPos[i] = guess[i];
            nonGrayCount[idx]++;
        }

        else if (colors[i] == TileColor::YELLOW) {
            currentClues.forbiddenPos[i][idx] = true;
            nonGrayCount[idx]++;
        }
        else {
            currentClues.forbiddenPos[i][idx] = true;
            hasGray[idx] = true;
        }
    }
    for (int c = 0; c < ALPHABET_SIZE; c++) {
        //count the amount of copies
        currentClues.minCount[c] = max(currentClues.minCount[c], nonGrayCount[c]);
        if (hasGray[c])
            currentClues.maxCount[c] = min(currentClues.maxCount[c], nonGrayCount[c]);
    }
}

int GameController::calculateHintPenalty(int hintsCount) const {
    if (hintsCount <= 0) return 0;
    return hintsCount * HINT_BASE_PENALTY +
        (hintsCount * (hintsCount - 1) / 2) * HINT_PENALTY_STEP;
}

int GameController::calculateScore(int attemptsUsed, int hintsCount) const {
    int baseScore = (MAX_ATTEMPTS + 1 - attemptsUsed) * 100;
    int penalty = calculateHintPenalty(hintsCount);
    return max(MIN_WIN_SCORE, baseScore - penalty);
}

string GameController::normalizeInput(const string& raw) const {
    string clean;
    for (char ch : raw) {
        unsigned char uch = static_cast<unsigned char>(ch); // avoids MSVC crash on non-ASCII chars
        if (isspace(uch)) continue;
        clean += static_cast<char>(tolower(uch));
    }
    return clean;
}

bool GameController::isValidWordFormat(const string& word) const {
    if (word.size() != WORD_LENGTH) return false;
    for (char ch : word) {
        if (ch < 'a' || ch > 'z') return false;
    }
    return true;
}

// GUI calls this when starting or replaying a match
void GameController::startNewRound() {
    resetRound();
}

// GUI calls this when the user presses Enter with a 5-letter word
GuessResult GameController::submitGuess(const string& rawGuess) {
    if (status != GameStatus::PLAYING) return GuessResult::GAME_OVER;
    string guess = normalizeInput(rawGuess);
    if (!isValidWordFormat(guess)) return GuessResult::INVALID_FORMAT;
    if (!dictionary.contains(guess)) return GuessResult::NOT_IN_DICTIONARY;
    handleGuess(guess);
    return GuessResult::ACCEPTED;
}

// GUI calls this when the user clicks the Hint button
vector<string> GameController::requestHints() {
    if (status != GameStatus::PLAYING) return {};
    int currentAttempt = int(board.size());
    if (lastHintAttempt == currentAttempt) return cachedHints; // already asked on this turn, return same hints for free

    auto matching = hintTrie.getMatchingWords(currentClues);
    cachedHints = hintHeap.getTopHints(matching, TOP_HINTS_COUNT);
    lastHintAttempt = currentAttempt;
    hintsUsed++;
    return cachedHints;
}

// validates username has no spaces and isn't empty
bool GameController::setUsername(const string& rawName) {
    if (rawName.empty()) return false;
    for (char ch : rawName) {
        if (isspace(static_cast<unsigned char>(ch))) return false;
    }
    currentUsername = rawName;
    return true;
}

// lets the GUI force-save before closing the window
void GameController::saveProgress() const {
    saveLeaderboard();
}

// getters below simply expose private state for the GUI to draw each frame
const string& GameController::getUsername() const {
    return currentUsername;
}

const vector<GuessRow>& GameController::getBoard() const {
    return board;
}

GameStatus GameController::getStatus() const {
    return status;
}

const string& GameController::getSecretWord() const {
    return secretWord;
}

int GameController::getHintsUsed() const {
    return hintsUsed;
}

int GameController::getNextHintPenalty() const {
    if (status != GameStatus::PLAYING) return 0;
    if (lastHintAttempt == int(board.size())) return 0; // already unlocked on this turn
    return HINT_BASE_PENALTY + hintsUsed * HINT_PENALTY_STEP;
}

int GameController::getTotalHintPenalty() const {
    return calculateHintPenalty(hintsUsed);
}

int GameController::getLastRoundScore() const {
    return lastRoundScore;
}

int GameController::getPlayerRank() const {
    return leaderboard.getPlayerRank(currentUsername);
}

vector<PlayerRecord> GameController::getTopLeaderboard(int k) const {
    return leaderboard.getTopK(k);
}