#include "Trie.h"


// ---------------------------------------------------------------------------
// Construction / destruction
// ---------------------------------------------------------------------------

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    destroyRecursive(root);
    root = nullptr;
}

// Post-order delete: free every child subtree first, then the node itself.
void Trie::destroyRecursive(TrieNode* node) {
    if (node == nullptr) return;

    for (int i = 0; i < ALPHABET_SIZE; ++i) {
        destroyRecursive(node->children[i]);
    }
    delete node;
}

// ---------------------------------------------------------------------------
// Insert
// ---------------------------------------------------------------------------

void Trie::insert(const string& word) {
    TrieNode* curr = root;

    for (char ch : word) {
        int idx = ch - 'a';

        // nedman eno bas lowercase letters mawgoden felkelma
        
        if (idx < 0 || idx >= ALPHABET_SIZE) return;

        if (curr->children[idx] == nullptr) {
            curr->children[idx] = new TrieNode();
        }
        curr = curr->children[idx];
    }

    curr->isEndOfWord = true;
}

// ---------------------------------------------------------------------------
// Search (the hint filter)
// ---------------------------------------------------------------------------

void Trie::searchRecursive(TrieNode* node,int depth,string& currentWord,int letterCounts[ALPHABET_SIZE],const ClueState& clues,vector<string>& results) const {
    if (node == nullptr) return;

    // BASE CASE: we've picked 5 letters.
    if (depth == WORD_LENGTH) {
        if (!node->isEndOfWord) return;

        // Every yellow/green letter must appear at least minCount times.
        for (int c = 0; c < ALPHABET_SIZE; ++c) {
            if (letterCounts[c] < clues.minCount[c]) return;
        }

        results.push_back(currentWord);
        return;
    }

    // RECURSIVE STEP: try each possible next letter.
    for (int c = 0; c < ALPHABET_SIZE; ++c) {
        // 1. No dictionary word continues with this letter.
        if (node->children[c] == nullptr) continue;

        // 2. GREEN: this position is locked to a specific letter.
        if (clues.fixedPos[depth] != '\0' && clues.fixedPos[depth] != char('a' + c)) {
            continue;
        }

        // 3. YELLOW/GRAY: this letter is known NOT to belong in this position.
        if (clues.forbiddenPos[depth][c]) continue;

        // 4. MAX / DUPLICATE: using this letter again would exceed its cap.
        if (letterCounts[c] + 1 > clues.maxCount[c]) continue;

        // Choose
        currentWord.push_back(char('a' + c));
        letterCounts[c]++;

        // Explore
        searchRecursive(node->children[c], depth + 1, currentWord, letterCounts, clues, results);

        // Un-choose (backtrack)
        letterCounts[c]--;
        currentWord.pop_back();
    }
}

vector<string> Trie::getMatchingWords(const ClueState& clues) const {
    vector<string> results;
    string currentWord;
    int letterCounts[ALPHABET_SIZE] = { 0 };

    searchRecursive(root, 0, currentWord, letterCounts, clues, results);
    return results;
}

// ---------------------------------------------------------------------------
// Clear
// ---------------------------------------------------------------------------

void Trie::clear() {
    destroyRecursive(root);
    root = new TrieNode();
}