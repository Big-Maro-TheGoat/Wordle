#include <iostream>
#include <algorithm>
#include "AVLTree.h"
using namespace std;

// Constructor: initializes the AVLTree by setting the root to nullptr
AVLTree::AVLTree() {
    root = nullptr;
}

// Deletes every node in the tree/sub tree. (using post order)
void AVLTree::destroyRecursive(AVLNode* node) {
    if (node == nullptr) {
        return;
    }

    destroyRecursive(node->left);
    destroyRecursive(node->right);
    delete node;

}
// AVLTree's destructor
AVLTree::~AVLTree() {
    destroyRecursive(root);
}
// Deletes all players and leaves an empty tree.
void AVLTree::clear() {
    destroyRecursive(root);
    root = nullptr;

}
// returns the tree total number of nodes (in other words total number of players)
int AVLTree::size() const {
    return getSubtreeSize(root);
        
}

// Returns the height of the given node, or 0 if it is nullptr (Helper Function)
int AVLTree::getHeight(AVLNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    return node->height;
}

// Returns how many nodes are in this node's subtree (itself + everything below it).
// Returns 0 for nullptr; a leaf has size 1. (Helper Function)
int AVLTree::getSubtreeSize(AVLNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    return node->subtreeSize;
}

// Calculates the Balance Factor of the node by subtracting the right child node height from the left child node height
int AVLTree::getBalanceFactor(AVLNode* node) const {
    if (node == nullptr) {
        return 0;
    }
    int balancefactor = getHeight(node->left) - getHeight(node->right);
    return balancefactor;
}

// Update Node's Height and SubtreeSize Fields
void AVLTree::updateNodeStats(AVLNode* node) {
    if (node == nullptr) {
        return;
    }
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    node->subtreeSize = 1 + getSubtreeSize(node->left) + getSubtreeSize(node->right);
}

// Returns true if Player A SHOULD be placed below (left of) Player B (A ranks lower)
bool AVLTree::isLess(const PlayerRecord& a, const PlayerRecord& b) const {
    if (a.score != b.score) { // if the players scores are not equal, decide by the scores.
        return a.score < b.score;
}
    return a.username > b.username; // if the scores are tied, it is decided based on the Player's name.
}

// Right Rotation mechanism for the AVLTree
AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left; // Node That's going to replace Y spot when Y rotates right
    AVLNode* xchild = x->right; // That Node child that's going to be transferred to Y because it sits between X and Y so it has to be greater than X and Smaller Than Y.

    // Y becomes X's right child and X's original right child (if there's any) is transferred to Y left pointer.
    x->right = y;
    y->left = xchild;

    updateNodeStats(y); // updates the node height and subtree size, Y first because it's now below X and X depends on its stats.
    updateNodeStats(x);
    
    return x;
}

// Left Rotation Mechanism for the AVLTree

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right; // Node that's going to take X place by left rotation
    AVLNode* ychild = y->left; // preserving the Y node child so that X can adopt the child.
    
    // X becomes Y's left child after rotation and X adopts Y's previous left child as its right child.
    y->left = x;
    x->right = ychild;


    updateNodeStats(x);
    updateNodeStats(y);

    return y;

}

// Checks the node balance factor and whether it needs any rotations and returns the node with any necessary changes.
AVLNode* AVLTree::rebalance(AVLNode* node) {
    if (node == nullptr) {
        return nullptr;
    }

    int balance = getBalanceFactor(node);


    if (balance > 1) {
        if (getBalanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left); // LR: Gotta left rotate Node's left child before we right rotate the Node.
        }
        return rotateRight(node); // right rotate the node (LL)
    }


    if (balance < -1) {
        if (getBalanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right); //RL Gotta right rotate the Node's right child before we left roate the node.
      }
        return rotateLeft(node); //Left Rotate the node. (RR)
    }

    return node;
}

void AVLTree::insertOrUpdate(const string& username, int score) {
    int oldscore;

    if (findScoreByUsername(root, username, oldscore)) {
        root = removeNode(root, PlayerRecord(username, oldscore));
        root = insertNode(root, PlayerRecord(username, oldscore + score));

    }

    else {
        root = insertNode(root, PlayerRecord(username, score));
    }
}


AVLNode* AVLTree::insertNode(AVLNode* node, const PlayerRecord& record) {
    // Case A: Found Empty Spot
    if (node == nullptr) {
        return new AVLNode(record);
    }

    // Choosing which side to go (left or right) depending on the values stored in the records
    if (isLess(record, node->data)) {
        node->left = insertNode(node->left, record);
    }
    else if (isLess(node->data, record)) {
        node->right = insertNode(node->right, record);
    }

    // Same Score and Name Already Exists, Return the Node.
    else {
        return node;
    }
    // As we go up from the last stack frame to the first one we update each node in the path stats and rebalance them.
    updateNodeStats(node);
    return rebalance(node);
}


// Finds the player score using the player's username, if not found it returns false and no score! if found returns true and the score.
bool AVLTree::findScoreByUsername(AVLNode* node, const string& username, int& outScore) const {
   // Player Not Found... (using their username)
    if (node == nullptr) {
        return false;
    }
    // Player found using their username, return both the score and true.
    if (node->data.username == username) {
        outScore = node->data.score;
        return true;
    }

    if (findScoreByUsername(node->left, username, outScore)) {
        return true;
    }

    return findScoreByUsername(node->right, username, outScore);

}


// Returns the smallest node which is basically the leftmost of the subtree.
AVLNode* AVLTree::findMinNode(AVLNode* node) const {
    if (node == nullptr) { // Checks if there's a node or not before the while.
        return nullptr;
    }
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// removes a player
AVLNode* AVLTree::removeNode(AVLNode* node, const PlayerRecord& target) {
// Player Not Found
    if (node == nullptr) {
        return nullptr;
    }
    // Is the player less than the current node data? if so go left.
    if (isLess(target, node->data)) {
        node->left = removeNode(node->left, target);
    }
    // Is the current player node/record less than the target player? if so go right.
    else if (isLess(node->data, target)) {
        node->right = removeNode(node->right, target);
    }
    
    else {
        
      //   Player Record / node has no children (Case 1)
        if (node->left == nullptr && node->right == nullptr) {

            delete node;
            return nullptr;
        }

      // Player Record / node has a child and it's the right child. (case 2)
        if (node->left == nullptr) {
            AVLNode* child = node->right;
            delete node;
            return child; // returns the child to the previous call
        }
      // Player Record / node has a child and it's the left child. (case 2)
        if (node->right == nullptr) {
            AVLNode* child = node->left;
            delete node;
            return child; // returns the child to the previous call
        }
        // Player Record / node has two children (case 3)
        AVLNode* successor = findMinNode(node->right); // we find the child in the right subtree leftmost (which is the inorder successor to replace the node that's about to be deleted)
        node->data = successor->data; // replace the data.
        node->right = removeNode(node->right, successor->data); // find the successor node and delete it and return its child if it has one.
    }
    // update the height and subtree Size as we go up and do any necessary rebalancing.
    updateNodeStats(node);
    return rebalance(node);

}

// Reverse in-order transversal (right->node->left) and adds players to results vector
void AVLTree::collectTopDescending(AVLNode* node, int k, vector<PlayerRecord>& results) const {
    
    // the node is null ptr (base case) return
    if (node == nullptr) {
        return;
    }
    // Checks if we are at the required size (if K = 0 collect everone)
    if (k > 0 && (int)results.size() >= k) {
        return;
    }
    collectTopDescending(node->right, k, results);
    
    // Checks again after we insert all the right
    if (k > 0 && (int)results.size() >= k) {
        return;
    }
    // push the data to the vector
    results.push_back(node->data);
    collectTopDescending(node->left, k, results);
}


// Return top K players, with the highest scores at the first spot.
vector<PlayerRecord> AVLTree::getTopK(int k) const {
    vector<PlayerRecord> results;
    collectTopDescending(root, k, results);
    return results;
}


// print top 10

void AVLTree::printTop10() const {
    vector<PlayerRecord> top = getTopK(TOP_LEADERBOARD_COUNT); // which is 10

    if (top.empty()) {
        cout << "Leaderboard is empty!" << endl;
        return;
    }

    // print TOP 10 players.
    cout << "===== TOP " << TOP_LEADERBOARD_COUNT << " =====" << endl;
    for (int i = 0; i < (int)top.size(); i++) {
        cout << i + 1 << ". " << top[i].username << " - " << top[i].score << endl;
    }
}


vector<PlayerRecord> AVLTree::getAllPlayers() const {
    vector<PlayerRecord> results;
    // returns every player, highest first (K = 0 means no limit)
    collectTopDescending(root, 0, results);
    return results;
}


int AVLTree::getPlayerRank(const string& username) const {
    // find player's score.
    int score;

    if (!findScoreByUsername(root, username, score)) {
        return -1;
    }
    PlayerRecord target(username, score);
    int rank = 1;
    AVLNode* current = root;

    while (current != nullptr) {
        if (isLess(target, current->data)) {
            // Target is lower therefore current and its whole right subtree beat the target in terms of scoring.
            rank += 1 + getSubtreeSize(current->right);
            current = current->left;
        }
        else if (isLess(current->data, target)) {
            // Target is higher in terms of score therefore no need to lower target in the leaderboard
            current = current->right;
        }

        else {
            // Found the player record / node COUNT every Player Record in their right subtree (because they have higher score)
            rank += getSubtreeSize(current->right);
            return rank;
        
        }   
    }





    return -1;

}


