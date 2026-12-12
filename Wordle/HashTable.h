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
    int hashFunction(const std::string& word) const {
        int hash = 0;

        for (char c : word) {
            hash = (hash * 31 + c) % tableSize;
        }

        return hash;
    };

public:
    // Default prime size gives fast O(1) lookup for 2,000-15,000 word dictionaries
    explicit HashTable(int size = 10007) {
        tableSize = size;
        wordCount = 0;

        buckets = new HashNode * [tableSize];

        for (int i = 0; i < tableSize; i++) {
            buckets[i] = nullptr;
        }
    };
    // Frees all linked list nodes and the bucket array
    ~HashTable() {
        clear();
        delete[] buckets;
    };

    // Prevent shallow copies that cause double-free memory errors
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    // Inserts a lowercase 5-letter word (ignores duplicates)
    void insert(const std::string& word) {
        int index = hashFunction(word);

        HashNode* current = buckets[index];

        // Check for duplicates
        while (current != nullptr) {
            if (current->word == word) {
                return;
            }

            current = current->next;
        }

        // Insert at the beginning of the linked list
        buckets[index] = new HashNode(word, buckets[index]);

        wordCount++;
    };

    // Returns true if the word exists in the dictionary
    bool contains(const std::string& word) const {
        int index = hashFunction(word);

        HashNode* current = buckets[index];

        while (current != nullptr) {
            if (current->word == word) {
                return true;
            }

            current = current->next;
        }

        return false;
    };

    // Evaluates a guess against secretWord using Wordle 2-pass duplicate rules
    std::array<TileColor, WORD_LENGTH> evaluateGuess(
        const std::string& guess,
        const std::string& secretWord) const {
        std::array<TileColor, WORD_LENGTH> result;

        bool used[WORD_LENGTH] = { false };

        // First pass: Find green letters
        for (int i = 0; i < WORD_LENGTH; i++) {
            if (guess[i] == secretWord[i]) {
                result[i] = TileColor::GREEN;
                used[i] = true;
            }
        }

        // Second pass: Find yellow and gray letters
        for (int i = 0; i < WORD_LENGTH; i++) {

            if (guess[i] == secretWord[i]) {
                continue;
            }

            bool found = false;

            for (int j = 0; j < WORD_LENGTH; j++) {

                if (!used[j] && guess[i] == secretWord[j]) {
                    result[i] = TileColor::YELLOW;
                    used[j] = true;
                    found = true;
                    break;
                }
            }

            if (!found) {
                result[i] = TileColor::GRAY;
            }
        }

        return result;
    };

    // Deletes all linked list nodes while keeping the bucket array reusable
    void clear() {
        for (int i = 0; i < tableSize; i++) {
            HashNode* current = buckets[i];

            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;

                delete temp;
            }

            buckets[i] = nullptr;
        }

        wordCount = 0;
    };

    // Returns total number of unique words stored
    int size() const {
        return wordCount;
    };
};