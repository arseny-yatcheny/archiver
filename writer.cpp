#include "writer.h"

#include <fstream>
#include <iostream>

const int CNT_BIT = 9;
const int CHAR_SIZE = 8;

Writer::~Writer() {
}

Writer::Writer(std::ostream& stream) : stream_(stream), cnt_bits(0), buf(0) {
}

void Writer::WriteBit(bool bit) {
    if (bit) {
        buf += 1 << cnt_bits;
    }
    ++cnt_bits;
    if (cnt_bits == CHAR_SIZE) {
        stream_ << buf;
        buf = 0;
        cnt_bits = 0;
    }
}

void Writer::WriteCode(const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) {
        WriteBit(static_cast<bool>(s[i] - '0'));
    }
}

void Writer::WriteNumber(uint16_t number) {
    for (int i = 0; i < CNT_BIT; ++i) {
        WriteBit((number >> i) & 1);
    }
}

void Writer::WriteChar(uint16_t symbol) {
    unsigned char ans = 0;
    for (int i = 0; i < CNT_BIT; ++i) {
        if (symbol >> i & 1) {
            ans += 1 << i;
        }
    }
    stream_ << ans;
}

void Writer::EndWrite() {
    if (cnt_bits > 0) {
        stream_ << buf;
        cnt_bits = 0;
        buf = 0;
    }
}
