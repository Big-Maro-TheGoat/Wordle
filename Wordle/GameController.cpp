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
        else handleGuess(input);
    }
    finishRound();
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

void GameController::handleHintRequest() {
    auto topHints = requestHints(); // reuses the shared hint logic
    drawHints(topHints);
    this_thread::sleep_for(chrono::seconds(3));
}

void GameController::finishRound() {
    clearScreen();
    drawBoard();//incase they win y3ne
    if (status == GameStatus::WON) {
        cout << "Your Final Score is: " << lastRoundScore << "\n"; // reads score already saved in handleGuess
    }
    else cout << "YOU LOST THE WORD WAS: " << secretWord << "\n";

    int rank = leaderboard.getPlayerRank(currentUsername);
    if (rank != -1) cout << "YOUR RANK IS: #" << rank << "\n";
    else cout << "NOT RANKED!\n";

    leaderboard.printTop10();
    cout << "Press Enter to return..";
    string x; getline(cin, x);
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

void GameController::promptUsername() {
    while (true) {
        cout << "Enter Username: ";
        string name;
        getline(cin, name);

        if (!setUsername(name)) { // reuses the same username validation as GUI
            cout << "Invalid username. Try again.\n";
            continue;
        }
        break;
    }
}

void GameController::clearScreen() const {
    system("cls");
}

void GameController::drawMainMenu() const {
    clearScreen();
    cout << "=== WORDLE ===\n";
    cout << "PLAYER: " << currentUsername << "\n\n";

    cout << "1. Play New Game\n";
    cout << "2. Top 10 Leaderboard\n";
    cout << "3. Check My Rank\n";
    cout << "4. Switch Player\n";
    cout << "5. Save & Exit\n";

    cout << "Enter Your Choice (1-5): ";
}

void GameController::printColoredTile(char ch, TileColor color) const {
    char upper = char(toupper(static_cast<unsigned char>(ch))); //toupper btrg3 int
    //this are windows style commands to make colors appear instead of text
    if (color == TileColor::GREEN)
        cout << "\03[1;37;42m " << upper << " \033[0m ";

    else if (color == TileColor::YELLOW)
        cout << "\03[1;37;43m " << upper << " \033[0m ";

    else if (color == TileColor::GRAY)
        cout << "\03[1;37;100m " << upper << " \033[0m ";

    else cout << "[   ] ";
}

void GameController::drawBoard() const {
    cout << "=== WORDLE ===\n";
    cout << "HINTS USED: " << hintsUsed << "\n";

    for (int row = 0; row < MAX_ATTEMPTS; row++) {
        if (row < board.size()) {
            for (int col = 0; col < WORD_LENGTH; col++) {
                printColoredTile(board[row].word[col], board[row].colors[col]);
            }
        }
        else {
            for (int col = 0; col < WORD_LENGTH; col++) {
                printColoredTile(' ', TileColor::EMPTY);
            }
        }
        cout << "\n";
    }
}

void GameController::drawHints(const vector<string>& hints) const {
    if (hints.empty()) {
        cout << "No Matching Words!\n";
        return;
    }
    cout << "\nTop Hints:\n";

    for (int i = 0; i < hints.size(); i++) {
        cout << i + 1 << ". ";
        for (char ch : hints[i]) {
            cout << char(toupper(static_cast<unsigned char>(ch)));
        }
        cout << "\n";
    }
}

void GameController::showLeaderboard() const {
    clearScreen();
    leaderboard.printTop10();
    cout << "Press Enter To Continue...";
    string x; getline(cin, x);
}

void GameController::showPlayerRank() const {
    clearScreen();
    int rank = leaderboard.getPlayerRank(currentUsername);
    if (rank != -1) {
        cout << currentUsername << " is currently ranked #" << rank << " !\n";
    }
    else cout << "NOT RANKED!\n";

    cout << "Press Enter To Continue...";
    string x; getline(cin, x);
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