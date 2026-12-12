#include "HashTable.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "AVLTree.h"

#include <algorithm>
#include <iostream>
#include <map>
#include <unordered_set>

using namespace std;

// Temporary file-scope storage for local testing (no .h changes needed)
static unordered_set<string> stubDict;
static map<string, int> stubLeaderboard;

//// ============================================================================
//// 1. MO5TAR'S STUB (Delete once HashTable.cpp is added)
//// ============================================================================
//HashTable::HashTable(int size) : buckets(nullptr), tableSize(size), wordCount(0) {}
//HashTable::~HashTable() {}
//
//void HashTable::insert(const string& word) {
//    if (stubDict.insert(word).second) {
//        wordCount++;
//    }
//}
//
//bool HashTable::contains(const string& word) const {
//    return stubDict.count(word) > 0;
//}
//
//array<TileColor, WORD_LENGTH> HashTable::evaluateGuess(
//    const string& guess,
//    const string& secretWord) const {
//    array<TileColor, WORD_LENGTH> colors;
//    colors.fill(TileColor::GRAY);
//    bool used[WORD_LENGTH] = { false };
//
//    // Pass 1: Greens
//    for (int i = 0; i < WORD_LENGTH; i++) {
//        if (guess[i] == secretWord[i]) {
//            colors[i] = TileColor::GREEN;
//            used[i] = true;
//        }
//    }
//    // Pass 2: Yellows
//    for (int i = 0; i < WORD_LENGTH; i++) {
//        if (colors[i] == TileColor::GREEN) continue;
//        for (int j = 0; j < WORD_LENGTH; j++) {
//            if (!used[j] && guess[i] == secretWord[j]) {
//                colors[i] = TileColor::YELLOW;
//                used[j] = true;
//                break;
//            }
//        }
//    }
//    return colors;
//}
//
//void HashTable::clear() {
//    stubDict.clear();
//    wordCount = 0;
//}
//
//int HashTable::size() const {
//    return wordCount;
//}

// ============================================================================
// 2. NOUR'S STUB (Delete once Trie.cpp is added)
// ============================================================================
//Trie::Trie() : root(nullptr) {}
//Trie::~Trie() {}
//
//void Trie::insert(const string& word) {}
//
//vector<string> Trie::getMatchingWords(const ClueState& clues) const {
//    vector<string> matches;
//    for (const string& w : stubDict) {
//        bool ok = true;
//        int freq[ALPHABET_SIZE] = { 0 };
//        for (int i = 0; i < WORD_LENGTH; i++) {
//            int idx = w[i] - 'a';
//            if (clues.fixedPos[i] != '\0' && w[i] != clues.fixedPos[i]) { ok = false; break; }
//            if (clues.forbiddenPos[i][idx]) { ok = false; break; }
//            freq[idx]++;
//        }
//        for (int c = 0; ok && c < ALPHABET_SIZE; c++) {
//            if (freq[c] < clues.minCount[c] || freq[c] > clues.maxCount[c]) ok = false;
//        }
//        if (ok) matches.push_back(w);
//    }
//    return matches;
//}
//
//void Trie::clear() {}

// ============================================================================
// 3. ISMAIL'S STUB (Delete once MaxHeap.cpp is added)
// ============================================================================
MaxHeap::MaxHeap() {}
void MaxHeap::push(const ScoredWord& item) { heap.push_back(item); }
ScoredWord MaxHeap::popMax() {
    if (heap.empty()) return ScoredWord();
    ScoredWord top = heap.back();
    heap.pop_back();
    return top;
}
bool MaxHeap::isEmpty() const { return heap.empty(); }
int MaxHeap::size() const { return static_cast<int>(heap.size()); }
void MaxHeap::clear() { heap.clear(); }

vector<string> MaxHeap::getTopHints(const vector<string>& validWords, int k) {
    vector<string> top;
    for (int i = 0; i < static_cast<int>(validWords.size()) && i < k; i++) {
        top.push_back(validWords[i]);
    }
    return top;
}

// ============================================================================
// 4. ALI'S STUB (Delete once AVLTree.cpp is added)
// ============================================================================
AVLTree::AVLTree() : root(nullptr) {}
AVLTree::~AVLTree() {}

void AVLTree::insertOrUpdate(const string& username, int score) {
    stubLeaderboard[username] += score;
}

vector<PlayerRecord> AVLTree::getTopK(int k) const {
    vector<PlayerRecord> all = getAllPlayers();
    if (static_cast<int>(all.size()) > k) {
        all.resize(k);
    }
    return all;
}

void AVLTree::printTop10() const {
    vector<PlayerRecord> top = getTopK(10);
    cout << "\n=== TOP 10 LEADERBOARD ===\n";
    if (top.empty()) {
        cout << "No players ranked yet.\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(top.size()); i++) {
        cout << i + 1 << ". " << top[i].username << " - " << top[i].score << " pts\n";
    }
}

int AVLTree::getPlayerRank(const string& username) const {
    vector<PlayerRecord> all = getAllPlayers();
    for (int i = 0; i < static_cast<int>(all.size()); i++) {
        if (all[i].username == username) return i + 1;
    }
    return -1;
}

vector<PlayerRecord> AVLTree::getAllPlayers() const {
    vector<PlayerRecord> all;
    for (const auto& entry : stubLeaderboard) {
        all.push_back({ entry.first, entry.second });
    }
    sort(all.begin(), all.end(), [](const PlayerRecord& a, const PlayerRecord& b) {
        return a.score > b.score;
        });
    return all;
}

void AVLTree::clear() {
    stubLeaderboard.clear();
}

int AVLTree::size() const {
    return static_cast<int>(stubLeaderboard.size());
}