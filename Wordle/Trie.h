#pragma once

#include <string>
#include <vector>

#include "Models.h"

//Trie
// 1- Store All words in tree
// 2- When asked for hint recurssivly check tree and remove useless Branches
// 3- Return all valid words
// 4- Clean Nodes in deconstruct


struct TrieNode {
    TrieNode* children[ALPHABET_SIZE]; // 26 pointers for 'a' to 'z'
    bool isEndOfWord;                  // true if a complete 5-letter word ends here

    TrieNode() : isEndOfWord(false) {
        for (int i = 0; i < ALPHABET_SIZE; ++i) {
            children[i] = nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;

    // Recursively deletes a node and all of its children to prevent memory leaks.
    void destroyRecursive(TrieNode* node);

    // Recursively walks the Trie from depth 0 to 4 to collect all valid words.
    void searchRecursive(TrieNode* node,
                         int depth,
                         std::string& currentWord,
                         int letterCounts[ALPHABET_SIZE],
                         const ClueState& clues,
                         std::vector<std::string>& results) const;

public:
    // Create the empty root node: root = new TrieNode();
    Trie();

    // Free all memory by calling destroyRecursive(root);
    ~Trie();

    // Prevents accidental copies that cause crashes 
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    // Inserts a lowercase 5-letter word into the Trie.
    void insert(const std::string& word);

    // Main function called by GameController when the player asks for a HINT.
    std::vector<std::string> getMatchingWords(const ClueState& clues) const;

    // Deletes all words and resets the Trie to a fresh empty root.
    void clear();
};