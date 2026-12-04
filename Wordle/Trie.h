#pragma once

#include <string>
#include <vector>

#include "Models.h"

// ============================================================================
// NOUR'S FILE: 26-Branch Trie (Hint Filter)
// ============================================================================
// Your goal:
// 1. Store every dictionary word letter-by-letter in a tree (each node has 26
//    slots: index 0 = 'a', index 1 = 'b', ..., index 25 = 'z').
// 2. When the player types HINT, walk through the tree recursively and SKIP
//    any branch that breaks the player's current clues (for example, if spot 0
//    must be 'c', only check children[2] and ignore the other 25 branches).
// 3. Return all valid words that match the clues (Ismail's Max-Heap will pick
//    the best 5 from your list).
// 4. Clean up all nodes in the destructor so there are no memory leaks.
// ============================================================================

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
    // How to build:
    //   1. If node == nullptr, return.
    //   2. Loop i from 0 to 25 and call destroyRecursive(node->children[i]).
    //   3. delete node;
    void destroyRecursive(TrieNode* node);

    // Recursively walks the Trie from depth 0 to 4 to collect all valid words.
    // Parameters:
    //   node         - current node in the tree
    //   depth        - current letter position (0 to 4)
    //   currentWord  - letters picked so far (starts empty "")
    //   letterCounts - tracks how many times each letter ('a'-'z') was used in currentWord
    //   clues        - the player's ClueState from Models.h
    //   results      - list where you push_back() every valid 5-letter word you find
    //
    // How to build:
    //   BASE CASE (depth == WORD_LENGTH):
    //     - If node->isEndOfWord is false, return.
    //     - Check duplicate/yellow minimums: loop c from 0 to 25. If any
    //       letterCounts[c] < clues.minCount[c], this word is missing a required
    //       letter -> return without adding it.
    //     - Otherwise, results.push_back(currentWord) and return.
    //
    //   RECURSIVE STEP (depth < WORD_LENGTH):
    //     - Loop c from 0 to 25 (representing letter 'a' + c):
    //       1. If node->children[c] == nullptr -> skip (no words go this way).
    //       2. GREEN CHECK: If clues.fixedPos[depth] != '\0' AND
    //          clues.fixedPos[depth] != ('a' + c) -> skip this branch!
    //       3. YELLOW/GRAY POSITION CHECK: If clues.forbiddenPos[depth][c] is true
    //          -> skip this branch!
    //       4. MAX / DUPLICATE CHECK: If letterCounts[c] + 1 > clues.maxCount[c]
    //          -> skip! (This skips Gray letters whose maxCount is 0, AND prevents
    //          too many copies of a duplicate letter.)
    //       5. Choose this letter:
    //            currentWord.push_back('a' + c);
    //            letterCounts[c]++;
    //       6. Recurse:
    //            searchRecursive(node->children[c], depth + 1, currentWord, letterCounts, clues, results);
    //       7. Undo choice (backtrack) before trying the next letter:
    //            letterCounts[c]--;
    //            currentWord.pop_back();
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

    // Prevents accidental copies that cause crashes (leave as "= delete")
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    // Inserts a lowercase 5-letter word into the Trie.
    // How to build:
    //   1. Start TrieNode* curr = root.
    //   2. For each char ch in word:
    //        int idx = ch - 'a';
    //        if (curr->children[idx] == nullptr) curr->children[idx] = new TrieNode();
    //        curr = curr->children[idx];
    //   3. Mark curr->isEndOfWord = true.
    void insert(const std::string& word);

    // Main function called by GameController when the player asks for a HINT.
    // How to build:
    //   1. Create an empty vector<string> results, empty string currentWord,
    //      and int letterCounts[ALPHABET_SIZE] = {0}.
    //   2. Call searchRecursive(root, 0, currentWord, letterCounts, clues, results).
    //   3. Return results.
    std::vector<std::string> getMatchingWords(const ClueState& clues) const;

    // Deletes all words and resets the Trie to a fresh empty root.
    void clear();
};