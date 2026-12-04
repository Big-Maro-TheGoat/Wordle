#pragma once

#include <string>
#include <vector>

#include "Models.h"

// ============================================================================
// ALI'S FILE: Self-Balancing AVL Tree (Leaderboard & Instant Rank)
// ============================================================================
// Your goal:
// 1. Store all players sorted by score in a self-balancing AVL Tree using
//    Left and Right rotations so the tree never leans too far to one side.
// 2. Support inserting a new player OR updating an existing player's score.
// 3. Print / return the Top 10 highest-scoring players.
// 4. Track 'subtreeSize' on every node so you can calculate any player's exact
//    rank (1st, 2nd, 15th...) instantly without scanning the whole tree.
//
// SORTING RULE (keep this consistent in insert, remove, and rank):
//   - Smaller score goes LEFT, bigger score goes RIGHT.
//   - If two players have the EXACT SAME score, compare usernames alphabetically
//     so higher alphabetical names ('A') go RIGHT and print first on ties.
//   - Use the helper isLess(a, b) below so every function uses the exact same rule!
// ============================================================================

struct AVLNode {
    PlayerRecord data; // Contains .username and .score (from Models.h)
    AVLNode* left;
    AVLNode* right;
    int height;        // Height of this node (starts at 1 for a new leaf)
    int subtreeSize;   // Total nodes in this subtree: 1 + left->subtreeSize + right->subtreeSize

    explicit AVLNode(const PlayerRecord& record)
        : data(record), left(nullptr), right(nullptr), height(1), subtreeSize(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    // --- Safe Node Helpers (handle nullptr cleanly) ---
    // Returns node->height (or 0 if node == nullptr).
    int getHeight(AVLNode* node) const;

    // Returns node->subtreeSize (or 0 if node == nullptr).
    int getSubtreeSize(AVLNode* node) const;

    // Returns getHeight(node->left) - getHeight(node->right) (or 0 if nullptr).
    // > +1 means Left-heavy; < -1 means Right-heavy.
    int getBalanceFactor(AVLNode* node) const;

    // Recalculates BOTH height and subtreeSize for 'node' from its two children:
    //   node->height      = 1 + max(getHeight(node->left), getHeight(node->right));
    //   node->subtreeSize = 1 + getSubtreeSize(node->left) + getSubtreeSize(node->right);
    // IMPORTANT: Call this after EVERY insert, delete, and rotation!
    void updateNodeStats(AVLNode* node);

    // Ordering rule: returns true if 'a' should go to the LEFT of 'b'.
    // Logic:
    //   if (a.score != b.score) return a.score < b.score;
    //   return a.username > b.username; // tie-breaker: "Ali" ranks above "Zaid"
    bool isLess(const PlayerRecord& a, const PlayerRecord& b) const;

    // --- Rotations ---
    // Right rotation (fixes Left-Left imbalance).
    // Remember to call updateNodeStats(oldRoot) FIRST, then updateNodeStats(newRoot)!
    AVLNode* rotateRight(AVLNode* y);

    // Left rotation (fixes Right-Right imbalance).
    // Remember to call updateNodeStats(oldRoot) FIRST, then updateNodeStats(newRoot)!
    AVLNode* rotateLeft(AVLNode* x);

    // Checks balance factor of 'node' and performs the needed rotation:
    //   - Balance > +1 and left child balance >= 0  -> rotateRight(node)        (LL)
    //   - Balance > +1 and left child balance < 0   -> rotateLeft(node->left), then rotateRight(node) (LR)
    //   - Balance < -1 and right child balance <= 0 -> rotateLeft(node)         (RR)
    //   - Balance < -1 and right child balance > 0  -> rotateRight(node->right), then rotateLeft(node) (RL)
    AVLNode* rebalance(AVLNode* node);

    // --- Recursive Core Operations ---
    // Standard BST insert using isLess(), then updateNodeStats() and rebalance().
    AVLNode* insertNode(AVLNode* node, const PlayerRecord& record);

    // Standard BST delete using isLess() (needed when updating an existing player's score),
    // then updateNodeStats() and rebalance().
    AVLNode* removeNode(AVLNode* node, const PlayerRecord& target);

    // Helper for removeNode: returns the leftmost (smallest) node in a subtree.
    AVLNode* findMinNode(AVLNode* node) const;

    // Searches the tree by username to check if a player already exists.
    // If found, writes their current score into 'outScore' and returns true.
    bool findScoreByUsername(AVLNode* node,
                             const std::string& username,
                             int& outScore) const;

    // Reverse in-order traversal (RIGHT -> CURRENT -> LEFT) so highest scores come first.
    // Stops early once results.size() == k (if k > 0).
    void collectTopDescending(AVLNode* node,
                              int k,
                              std::vector<PlayerRecord>& results) const;

    // Recursively deletes all nodes (left, right, then delete node).
    void destroyRecursive(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    // Prevents accidental copies that cause crashes (leave as "= delete")
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Inserts a new player, OR updates an existing player's score.
    // How to build:
    //   1. Call findScoreByUsername(root, username, oldScore).
    //   2. If found:
    //        - Delete their old node: root = removeNode(root, PlayerRecord(username, oldScore));
    //        - Decide how scores update (either add to oldScore or keep the higher score—
    //          confirm with the team! Example: int updated = oldScore + scoreToAdd;).
    //        - Insert the updated node: root = insertNode(root, PlayerRecord(username, updated));
    //   3. If not found:
    //        - root = insertNode(root, PlayerRecord(username, score));
    void insertOrUpdate(const std::string& username, int score);

    // Returns the Top k players (default 10), highest score first.
    std::vector<PlayerRecord> getTopK(int k = TOP_LEADERBOARD_COUNT) const;

    // Prints the Top 10 players neatly to the console (can call getTopK(10)).
    void printTop10() const;

    // Returns a player's 1-based rank instantly using subtreeSize (1 = #1 player),
    // or -1 if the player is not on the leaderboard.
    // How to build:
    //   1. Call findScoreByUsername(root, username, score). If false, return -1.
    //   2. Walk from curr = root down to PlayerRecord(username, score) with int rank = 1:
    //        - If target is LESS than curr->data (go LEFT):
    //            Every node in curr->right PLUS curr itself beats target!
    //            rank += 1 + getSubtreeSize(curr->right);
    //            curr = curr->left;
    //        - If target is GREATER than curr->data (go RIGHT):
    //            curr = curr->right;
    //        - If target == curr->data (FOUND):
    //            rank += getSubtreeSize(curr->right);
    //            return rank;
    int getPlayerRank(const std::string& username) const;

    // Returns ALL players in descending score order (used by GameController to save leaderboard.txt).
    std::vector<PlayerRecord> getAllPlayers() const;

    // Deletes all nodes and resets root = nullptr.
    void clear();

    // Returns total number of players stored (getSubtreeSize(root)).
    int size() const;
};