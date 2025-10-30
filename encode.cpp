#include "encode.h"
#include "reader.h"
#include "Trie.h"
#include "priority_queue.h"

#include <iostream>
#include <algorithm>
#include <map>

const uint16_t FILENAME_END = 256;
const uint16_t ONE_MORE_FILE = 257;
const uint16_t ARCHIVE_END = 258;

const std::string PATH_BEGIN = "/opt/shad/tasks/archiver/tests/data/compress_decompress/";

Encoder::~Encoder() {
}

Encoder::Encoder(const std::string& file_name, const std::string& archive_file, bool is_last_file, Writer& writer)
    : is_last_file_(is_last_file),
      symbols_count_(0),

      max_symbol_code_size_(0),
      file_name_(file_name),
      archive_file_(archive_file),
      writer_(writer) {
}

void Encoder::Encode() {
    BuildHaffman();
}

bool Encoder::IsLastFile() const {
    return is_last_file_;
}

void Encoder::FillCode(Trie* node, std::string current_code) {
    if (node->IsTerminal()) {
        codes_[node->GetSymbol()] = current_code;
    } else {
        if (node->GetLeft() != nullptr) {
            FillCode(node->GetLeft(), current_code + '0');
        }
        if (node->GetRight() != nullptr) {
            FillCode(node->GetRight(), current_code + '1');
        }
    }
    delete node;
}

std::string Encoder::StringCode(int x) {
    std::string ans;
    while (x > 0) {
        if (x & 1) {
            ans += '1';
        } else {
            ans += '0';
        }
        x /= 2;
    }
    std::ranges::reverse(ans);
    return (ans.empty() ? "0" : ans);
}

void Encoder::EncodeFile(const std::vector<std::pair<uint16_t, std::string>>& canonic_codes) {
    writer_.WriteNumber(symbols_count_);
    codes_.clear();
    for (const auto& [symbol, code] : canonic_codes) {
        writer_.WriteNumber(symbol);
    }
    std::map<uint16_t, uint16_t> cnt_lens;
    for (const auto& [symbol, code] : canonic_codes) {
        ++cnt_lens[code.size()];
        max_symbol_code_size_ = std::max(max_symbol_code_size_, static_cast<uint16_t>(code.size()));
    }
    for (const auto& [symbol, code] : canonic_codes) {
        codes_[symbol] = code;
    }
    for (int i = 1; i <= max_symbol_code_size_; ++i) {
        writer_.WriteNumber(cnt_lens[i]);
    }
    for (const char& el : file_name_) {
        writer_.WriteCode(codes_[el]);
    }
    writer_.WriteCode(codes_[FILENAME_END]);
    Reader reader;
    reader.OpenFile(PATH_BEGIN + file_name_);
    char symbol_in_file = '*';
    while (reader.in.get(symbol_in_file)) {
        writer_.WriteCode(codes_[symbol_in_file]);
    }
    if (is_last_file_) {
        writer_.WriteCode(codes_[ARCHIVE_END]);
    } else {
        writer_.WriteCode(codes_[ONE_MORE_FILE]);
    }
}

void Encoder::RenumerateCodes(Trie* root) {
    FillCode(root);
    std::vector<std::pair<uint16_t, std::string>> canonic_codes;
    for (const auto& [x, y] : codes_) {
        canonic_codes.emplace_back(x, y);
    }
    std::ranges::sort(canonic_codes, [&](const auto& x, const auto& y) {
        if (x.second.size() == y.second.size()) {
            return x.first < y.first;
        } else {
            return x.second.size() < y.second.size();
        }
    });
    canonic_codes[0].second = std::string(canonic_codes[0].second.size(), '0');
    int current_code = 0;
    for (size_t i = 0; i < canonic_codes.size(); ++i) {
        auto& [x, y] = canonic_codes[i];
        std::string cur_code = StringCode(current_code);
        while (cur_code.size() < y.size()) {
            cur_code = '0' + cur_code;
        }
        y = cur_code;
        if (i + 1 != canonic_codes.size()) {
            ++current_code;
            current_code <<= static_cast<uint16_t>(canonic_codes[i + 1].second.size() - canonic_codes[i].second.size());
        }
    }
    symbols_count_ = static_cast<uint16_t>(canonic_codes.size());
    EncodeFile(canonic_codes);
}

void Encoder::BuildHaffman() {
    Reader reader;
    std::unordered_map<uint16_t, int> cnt = reader.GetCntMap(PATH_BEGIN + file_name_);
    cnt[FILENAME_END] = 1;
    cnt[ONE_MORE_FILE] = 1;
    cnt[ARCHIVE_END] = 1;
    PriorityQueue queue;
    for (auto& [symbol, freq] : cnt) {
        Trie* node = new Trie(freq, symbol);
        queue.Push(node);
    }
    while (queue.Size() > 1) {
        std::pair<Trie*, Trie*> two_smallest = queue.GetTwoSmallest();
        auto [l, r] = two_smallest;
        Trie* new_node = new Trie(l, r);
        queue.Push(new_node);
    }
    Trie* root = queue.Top();
    RenumerateCodes(root);
}
