#include "Trie.h"

#include <queue>

class PriorityQueue {
public:
    PriorityQueue();

    ~PriorityQueue();

    std::pair<Trie*, Trie*> GetTwoSmallest();

    void Push(Trie* node);

    Trie* Pop();

    int Size();

    Trie* Top();

private:
    std::vector<Trie*> heap_;
};