// ============================================================================
// TempStubs.cpp (TEMPORARY PLACEHOLDER FILE)
// ============================================================================
// Purpose: Prevents linker errors while waiting for Mo5tar, Nour, Ismail, and
// Ali to finish their .cpp files.
//
// How to use:
// - As each teammate finishes their .cpp file and you add it to Visual Studio,
//   DELETE their section from this file.
// - Once all 4 teammates' .cpp files are added, delete TempStubs.cpp completely.
// ============================================================================

#include "HashTable.h"
#include "Trie.h"
#include "MaxHeap.h"
#include "AVLTree.h"

// ============================================================================
// 1. MO5TAR'S STUB (Delete once HashTable.cpp is added)
// ============================================================================
HashTable::HashTable(int size) : buckets(nullptr), tableSize(size), wordCount(0) {}

HashTable::~HashTable() {}

void HashTable::insert(const std::string& word) {
    // Stub: increment count so loadDictionary() tracks inserted words
    wordCount++;
}

bool HashTable::contains(const std::string& word) const {
    // Stub: return false during loadDictionary() so words aren't skipped as duplicates,
    // or change to 'return true;' temporarily when testing guesses in playRound()
    return false;
}

std::array<TileColor, WORD_LENGTH> HashTable::evaluateGuess(
    const std::string& guess,
    const std::string& secretWord) const {
    std::array<TileColor, WORD_LENGTH> dummyColors;
    dummyColors.fill(TileColor::GRAY);
    return dummyColors;
}

void HashTable::clear() {
    wordCount = 0;
}

int HashTable::size() const {
    return wordCount;
}

// ============================================================================
// 2. NOUR'S STUB (Delete once Trie.cpp is added)
// ============================================================================
Trie::Trie() : root(nullptr) {}

Trie::~Trie() {}

void Trie::insert(const std::string& word) {}

std::vector<std::string> Trie::getMatchingWords(const ClueState& clues) const {
    return {};
}

void Trie::clear() {}

// ============================================================================
// 3. ISMAIL'S STUB (Delete once MaxHeap.cpp is added)
// ============================================================================
MaxHeap::MaxHeap() {}

void MaxHeap::push(const ScoredWord& item) {
    heap.push_back(item);
}

ScoredWord MaxHeap::popMax() {
    if (heap.empty()) {
        return ScoredWord();
    }
    ScoredWord top = heap.back();
    heap.pop_back();
    return top;
}

bool MaxHeap::isEmpty() const {
    return heap.empty();
}

int MaxHeap::size() const {
    return static_cast<int>(heap.size());
}

void MaxHeap::clear() {
    heap.clear();
}

std::vector<std::string> MaxHeap::getTopHints(
    const std::vector<std::string>& validWords,
    int k) {
    return {};
}

// ============================================================================
// 4. ALI'S STUB (Delete once AVLTree.cpp is added)
// ============================================================================
AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() {}

void AVLTree::insertOrUpdate(const std::string& username, int score) {}

std::vector<PlayerRecord> AVLTree::getTopK(int k) const {
    return {};
}

void AVLTree::printTop10() const {}

int AVLTree::getPlayerRank(const std::string& username) const {
    return -1;
}

std::vector<PlayerRecord> AVLTree::getAllPlayers() const {
    return {};
}

void AVLTree::clear() {}

int AVLTree::size() const {
    return 0;
}