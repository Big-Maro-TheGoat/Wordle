#pragma once

#include <array>
#include <string>

#include "Models.h"

struct HashNode {
    std::string word;
    HashNode* next;

    explicit HashNode(const std::string& w, HashNode* n = nullptr)
        : word(w), next(n) {}
};

class HashTable {
private:
    HashNode** buckets;
    int tableSize;
    int wordCount;

    // Computes a bucket index in [0, tableSize - 1]
    int hashFunction(const std::string& word) const;

public:
    // Default prime size gives fast O(1) lookup for 2,000-15,000 word dictionaries
    explicit HashTable(int size = 10007);

    // Frees all linked list nodes and the bucket array
    ~HashTable();

    // Prevent shallow copies that cause double-free memory errors
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Inserts a lowercase 5-letter word (ignores duplicates)
    void insert(const std::string& word);

    // Returns true if the word exists in the dictionary
    bool contains(const std::string& word) const;

    // Evaluates a guess against secretWord using Wordle 2-pass duplicate rules
    std::array<TileColor, WORD_LENGTH> evaluateGuess(
        const std::string& guess,
        const std::string& secretWord) const;

    // Deletes all linked list nodes while keeping the bucket array reusable
    void clear();

    // Returns total number of unique words stored
    int size() const;
};