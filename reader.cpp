#include "reader.h"

#include <assert.h>
#include <fstream>
#include <iostream>

const int SIZE_CHAR = 8;

Reader::~Reader() {
}

Reader::Reader() : lst(SIZE_CHAR), buffer(0) {
}

std::unordered_map<uint16_t, int> Reader::GetCntMap(const std::string& file_name) {
    std::unordered_map<uint16_t, int> cnt_map;
    for (const char& symbol : file_name) {
        ++cnt_map[symbol];
    }
    std::ifstream in(file_name);
    char symbol = '*';
    while (in.get(symbol)) {
        ++cnt_map[symbol];
    }
    in.close();
    return cnt_map;
}

const int CNT_BIT = 9;

void Reader::OpenFile(const std::string& name_file) {
    in.open(name_file);
}

bool Reader::ReadBit() {
    if (lst == SIZE_CHAR) {
        lst = 0;
        buffer = in.get();
    }
    bool bit = (static_cast<int>(buffer) >> lst) & 1;
    ++lst;
    return bit;
}

uint16_t Reader::Readuint16T() {
    uint16_t ans = 0;
    for (int i = 0; i < CNT_BIT; ++i) {
        bool cur = ReadBit();
        if (cur) {
            ans += 1 << i;
        }
    }
    return ans;
}