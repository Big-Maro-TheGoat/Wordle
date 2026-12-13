#pragma once

#include <string>
#include <vector>
#include "Models.h"


// MaxHeap:
// 1. Take the list of remaining valid words that Nour's Trie found.
// 2. Give each word a score based on how common its letters are.
// 3. Put all scored words into an array-based Max-Heap so the highest-scoring
//    word always sits at index 0
// 4. Pop and return the Top 5 best words to show the player.


class MaxHeap {
private:
    // Array storing ScoredWord items (each has .word and .score from Models.h).
    // heap[0] must ALWAYS have the highest .score.
    std::vector<ScoredWord> heap;

    void heapifyUp(int index);

    // Moves the item at 'index' DOWN the heap until both children have <= score.

    void heapifyDown(int index);

    // Calculates a score for one word based on letter frequencies.
    double scoreWord(const std::string& word,
                     const int letterFreq[ALPHABET_SIZE]) const;

public:
    MaxHeap();

    // Adds a ScoredWord to the end of 'heap' and calls heapifyUp.
    void push(const ScoredWord& item);

    // Removes and returns the highest-scoring word (heap[0]).
    ScoredWord popMax();

    // Returns true if heap has no items.
    bool isEmpty() const;

    // Returns how many items are currently in the heap.
    int size() const;

    // Empties the heap (heap.clear()).
    void clear();

    // Main function called by GameController when the player asks for a HINT.

    std::vector<std::string> getTopHints(const std::vector<std::string>& validWords,
                                         int k = TOP_HINTS_COUNT);
};