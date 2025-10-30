#pragma once

#include <cstdint>

class Trie {
public:
    Trie(Trie *left_child, Trie *right_child);

    Trie(int freq, uint16_t symbol);

    Trie();

    ~Trie();

    int GetFreq() const;

    int GetSymbol() const;

    bool IsTerminal() const;

    Trie *GetLeft() const;

    Trie *GetRight() const;

    Trie *left_, *right_;

    int freq_;

    uint16_t symbol_;
};

bool IsLess(const Trie *a, const Trie *b);