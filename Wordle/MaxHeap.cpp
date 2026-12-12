#include "MaxHeap.h"

using namespace std;

MaxHeap::MaxHeap() {}

void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].score > heap[parent].score) {
            ScoredWord temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;
            index = parent;
        }
        else {
            break;
        }
    }
}

void MaxHeap::heapifyDown(int index) {
    int n = static_cast<int>(heap.size());

    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < n && heap[left].score > heap[largest].score) {
            largest = left;
        }
        if (right < n && heap[right].score > heap[largest].score) {
            largest = right;
        }

        if (largest != index) {
            ScoredWord temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;
            index = largest;
        }
        else {
            break;
        }
    }
}

double MaxHeap::scoreWord(const string& word, const int letterFreq[ALPHABET_SIZE]) const {
    bool seen[ALPHABET_SIZE] = { false };
    double totalScore = 0.0;

    for (char ch : word) {
        int idx = ch - 'a';
        if (idx >= 0 && idx < ALPHABET_SIZE && !seen[idx]) {
            seen[idx] = true;
            totalScore += letterFreq[idx];
        }
    }

    return totalScore;
}

void MaxHeap::push(const ScoredWord& item) {
    heap.push_back(item);
    heapifyUp(static_cast<int>(heap.size()) - 1);
}

ScoredWord MaxHeap::popMax() {
    if (heap.empty()) {
        return ScoredWord();
    }

    ScoredWord top = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
        heapifyDown(0);
    }

    return top;
}

bool MaxHeap::isEmpty() const {
    return heap.empty();
}

int MaxHeap::size() const {
    return static_cast<int>(heap.size());
}

void MaxHeap::clear() {
    heap.clear();
}

vector<string> MaxHeap::getTopHints(const vector<string>& validWords, int k) {
    clear();

    if (validWords.empty()) {
        return {};
    }

    int letterFreq[ALPHABET_SIZE] = { 0 };
    for (const string& word : validWords) {
        for (char ch : word) {
            int idx = ch - 'a';
            if (idx >= 0 && idx < ALPHABET_SIZE) {
                letterFreq[idx]++;
            }
        }
    }

    for (const string& word : validWords) {
        double s = scoreWord(word, letterFreq);
        push(ScoredWord(word, s));
    }

    vector<string> topHints;
    for (int i = 0; i < k && !isEmpty(); ++i) {
        topHints.push_back(popMax().word);
    }

    return topHints;
}