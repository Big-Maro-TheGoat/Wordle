#pragma once

#include <string>
#include <vector>

#include "Models.h"

// ============================================================================
// ISMAIL'S FILE: Array-Based Max-Heap (Top 5 Hint Picker)
// ============================================================================
// Your goal:
// 1. Take the list of remaining valid words that Nour's Trie found.
// 2. Give each word a score based on how common its letters are.
// 3. Put all scored words into an array-based Max-Heap so the highest-scoring
//    word always sits at index 0 (the top).
// 4. Pop and return the Top 5 best words to show the player.
//
// Array-based Heap index formulas (using 0-based indexing):
//   - Parent of index i:      (i - 1) / 2
//   - Left child of index i:  2 * i + 1
//   - Right child of index i: 2 * i + 2
// ============================================================================

class MaxHeap {
private:
    // Array storing ScoredWord items (each has .word and .score from Models.h).
    // heap[0] must ALWAYS have the highest .score.
    std::vector<ScoredWord> heap;

    // Moves the item at 'index' UP the heap until its parent has a >= score.
    // How to build:
    //   While index > 0:
    //     int parent = (index - 1) / 2;
    //     If heap[index].score > heap[parent].score:
    //       swap(heap[index], heap[parent]);
    //       index = parent;
    //     Else break;
    void heapifyUp(int index);

    // Moves the item at 'index' DOWN the heap until both children have <= score.
    // How to build:
    //   Loop:
    //     int left = 2 * index + 1;
    //     int right = 2 * index + 2;
    //     int largest = index;
    //     If left < heap.size() && heap[left].score > heap[largest].score -> largest = left;
    //     If right < heap.size() && heap[right].score > heap[largest].score -> largest = right;
    //     If largest != index:
    //       swap(heap[index], heap[largest]);
    //       index = largest;
    //     Else break;
    void heapifyDown(int index);

    // Calculates a score for one word based on letter frequencies.
    // How to build:
    //   1. Create bool seen[ALPHABET_SIZE] = {false} so duplicate letters inside
    //      the same word (like the two 'e's in "geese") aren't scored twice—
    //      words with 5 different common letters make better Wordle hints!
    //   2. Add up letterFreq[ch - 'a'] for each unique letter in 'word'.
    //   3. Return the total as a double.
    double scoreWord(const std::string& word,
                     const int letterFreq[ALPHABET_SIZE]) const;

public:
    MaxHeap();

    // Adds a ScoredWord to the end of 'heap' and calls heapifyUp(heap.size() - 1).
    void push(const ScoredWord& item);

    // Removes and returns the highest-scoring word (heap[0]).
    // How to build:
    //   1. Save top = heap[0].
    //   2. Move heap.back() into heap[0], then heap.pop_back().
    //   3. If heap is not empty, call heapifyDown(0).
    //   4. Return top.
    ScoredWord popMax();

    // Returns true if heap has no items.
    bool isEmpty() const;

    // Returns how many items are currently in the heap.
    int size() const;

    // Empties the heap (heap.clear()).
    void clear();

    // Main function called by GameController when the player asks for a HINT.
    // How to build:
    //   1. Call clear() to remove old hints from earlier turns.
    //   2. If validWords is empty, return an empty vector.
    //   3. Count how often each letter ('a'-'z') appears across all words in
    //      validWords -> store counts in int letterFreq[ALPHABET_SIZE] = {0}.
    //   4. For each word in validWords:
    //        double s = scoreWord(word, letterFreq);
    //        push(ScoredWord(word, s));
    //   5. Pop up to 'k' words (or until isEmpty() if fewer than 5 words exist)
    //      using popMax(), push their .word into a vector<string>, and return it.
    std::vector<std::string> getTopHints(const std::vector<std::string>& validWords,
                                         int k = TOP_HINTS_COUNT);
};