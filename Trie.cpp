#include "Trie.h"

#include <algorithm>

Trie::~Trie() {
}

Trie::Trie(int freq, uint16_t symbol) : left_(nullptr), right_(nullptr), freq_(freq), symbol_(symbol) {
}

Trie::Trie() : left_(nullptr), right_(nullptr) {
}

int Trie::GetFreq() const {
    return freq_;
}

int Trie::GetSymbol() const {
    return symbol_;
}

bool Trie::IsTerminal() const {
    return left_ == nullptr && right_ == nullptr;
}

Trie* Trie::GetLeft() const {
    return left_;
}

Trie* Trie::GetRight() const {
    return right_;
}

Trie::Trie(Trie* left_child, Trie* right_child)
    : left_(left_child),
      right_(right_child),
      freq_(left_child->freq_ + right_child->freq_),
      symbol_(std::min(left_child->symbol_, right_child->symbol_)) {
}

bool IsLess(const Trie* a, const Trie* b) {
    return std::make_pair(a->GetFreq(), a->GetSymbol()) < std::make_pair(b->GetFreq(), b->GetSymbol());
}
