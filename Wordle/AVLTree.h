#pragma once

#include <string>
#include <vector>
#include "Models.h"

struct AVLNode {
    PlayerRecord data;
    AVLNode* left;
    AVLNode* right;
    int height;
    int subtreeSize;

    explicit AVLNode(const PlayerRecord& record)
        : data(record), left(nullptr), right(nullptr), height(1), subtreeSize(1) {
    }
};

class AVLTree {
private:
    AVLNode* root;

    int  getHeight(AVLNode* node) const;
    int  getSubtreeSize(AVLNode* node) const;
    int  getBalanceFactor(AVLNode* node) const;
    void updateNodeStats(AVLNode* node);
    bool isLess(const PlayerRecord& a, const PlayerRecord& b) const;

    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* rebalance(AVLNode* node);

    AVLNode* insertNode(AVLNode* node, const PlayerRecord& record);
    AVLNode* removeNode(AVLNode* node, const PlayerRecord& target);
    AVLNode* findMinNode(AVLNode* node) const;

    bool findScoreByUsername(AVLNode* node, const std::string& username, int& outScore) const;
    void collectTopDescending(AVLNode* node, int k, std::vector<PlayerRecord>& results) const;
    void destroyRecursive(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insertOrUpdate(const std::string& username, int score);
    void clear();

    std::vector<PlayerRecord> getTopK(int k = TOP_LEADERBOARD_COUNT) const;
    std::vector<PlayerRecord> getAllPlayers() const;
    void printTop10() const;

    int getPlayerRank(const std::string& username) const;
    int size() const;
};