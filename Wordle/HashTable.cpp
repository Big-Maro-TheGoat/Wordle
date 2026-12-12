#include "HashTable.h"
#include <array>
#include <string>

#include "Models.h"

using namespace std;

HashTable::HashTable(int size) {
    tableSize = size;
    wordCount = 0;

    buckets = new HashNode * [tableSize];

    for (int i = 0; i < tableSize; i++) {
        buckets[i] = nullptr;
    }
}

HashTable::~HashTable() {
    clear();
    delete[] buckets;
}

int HashTable::hashFunction(const std::string& word) const {
    int hash = 0;

    for (char c : word) {
        hash = (hash * 31 + c) % tableSize;
    }

    return hash;
}

void HashTable::insert(const std::string& word) {
    int index = hashFunction(word);

    HashNode* current = buckets[index];

    while (current != nullptr) {
        if (current->word == word) {
            return;
        }

        current = current->next;
    }

    buckets[index] = new HashNode(word, buckets[index]);
    wordCount++;
}

bool HashTable::contains(const std::string& word) const {
    int index = hashFunction(word);

    HashNode* current = buckets[index];

    while (current != nullptr) {
        if (current->word == word) {
            return true;
        }

        current = current->next;
    }

    return false;
}

void HashTable::clear() {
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
}

int HashTable::size() const {
    return wordCount;
}

std::array<TileColor, WORD_LENGTH> HashTable::evaluateGuess(
    const std::string& guess,
    const std::string& secretWord) const {

    std::array<TileColor, WORD_LENGTH> result;
    bool used[WORD_LENGTH] = { false };

    // First pass: Green
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (guess[i] == secretWord[i]) {
            result[i] = TileColor::GREEN;
            used[i] = true;
        }
    }

    // Second pass: Yellow and Gray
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
}
