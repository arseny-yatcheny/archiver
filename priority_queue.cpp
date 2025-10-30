#include "priority_queue.h"

PriorityQueue::~PriorityQueue() {
}

PriorityQueue::PriorityQueue() {
    heap_.push_back(nullptr);
}

Trie* PriorityQueue::Top() {
    return heap_[1];
}

Trie* PriorityQueue::Pop() {
    Trie* ret = heap_[1];
    std::swap(heap_[1], heap_.back());
    heap_.pop_back();
    int u = 1;
    while (u * 2 < static_cast<int>(heap_.size())) {
        Trie* mn = heap_[u * 2];
        if (u * 2 + 1 < static_cast<int>(heap_.size()) && IsLess(heap_[u * 2 + 1], heap_[u * 2])) {
            mn = heap_[u * 2 + 1];
        }
        if (IsLess(heap_[u], mn)) {
            break;
        }
        if (u * 2 + 1 >= static_cast<int>(heap_.size()) || IsLess(heap_[u * 2], heap_[u * 2 + 1])) {
            std::swap(heap_[u], heap_[u * 2]);
            u *= 2;
        } else {
            std::swap(heap_[u], heap_[u * 2 + 1]);
            u *= 2;
            u++;
        }
    }
    return ret;
}

std::pair<Trie*, Trie*> PriorityQueue::GetTwoSmallest() {
    Trie* r = Pop();
    Trie* l = Pop();
    return std::make_pair(l, r);
}

int PriorityQueue::Size() {
    return static_cast<int>(heap_.size()) - 1;
}

void PriorityQueue::Push(Trie* node) {
    heap_.push_back(node);
    int u = static_cast<int>(heap_.size()) - 1;
    while (u > 1) {
        if (IsLess(heap_[u], heap_[u / 2])) {
            std::swap(heap_[u], heap_[u / 2]);
            u /= 2;
        } else {
            break;
        }
    }
}
