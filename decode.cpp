#include "decode.h"

#include "writer.h"

#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

const uint16_t CNT_BIT = 9;
const uint16_t FILENAME_END = 256;
const uint16_t ONE_MORE_FILE = 257;
const uint16_t ARCHIVE_END = 258;

void Decoder::ClearTree(Trie* node) {
    if (node->left_ != nullptr) {
        ClearTree(node->left_);
    }
    if (node->right_ != nullptr) {
        ClearTree(node->right_);
    }
    delete node;
}

Decoder::~Decoder() {
    ClearTree(root);
}

Decoder::Decoder() : root(new Trie), is_end_archive(false) {
}

std::vector<uint16_t> Decoder::GetSymbols(Reader& reader, uint16_t symbols_count) {
    std::vector<uint16_t> symbols;
    for (uint16_t j = 0; j < symbols_count; ++j) {
        uint16_t symbol = reader.Readuint16T();
        symbols.push_back(symbol);
    }
    return symbols;
}

std::string Decoder::StringCode(int x) {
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

void Decoder::AddCode(Trie* current_node, const std::string& code, size_t cur_pointer, uint16_t symbol) {
    if (cur_pointer == code.size()) {
        current_node->symbol_ = symbol;
        return;
    }
    if (code[cur_pointer] == '0') {
        if (current_node->left_ == nullptr) {
            current_node->left_ = new Trie;
        }
        AddCode(current_node->left_, code, cur_pointer + 1, symbol);
    } else {
        if (current_node->right_ == nullptr) {
            current_node->right_ = new Trie;
        }
        AddCode(current_node->right_, code, cur_pointer + 1, symbol);
    }
}

void Decoder::FillCodes(Reader& reader, uint16_t symbols_count) {
    std::unordered_map<std::string, uint16_t> codes;
    std::vector<uint16_t> symbols = GetSymbols(reader, symbols_count);
    std::map<uint16_t, uint16_t> cnt_codes;
    uint16_t sm = 0;
    for (uint16_t len_code = 1; sm != symbols_count; ++len_code) {
        uint16_t current_count = reader.Readuint16T();
        sm += current_count;
        cnt_codes[len_code] = current_count;
    }
    int current_code = 0;
    size_t current_len = 1;
    while (cnt_codes[current_len] == 0) {
        ++current_len;
    }
    for (size_t i = 0; i < symbols.size(); ++i) {
        std::string cur_code = StringCode(current_code);
        while (cur_code.size() < current_len) {
            cur_code = '0' + cur_code;
        }
        codes[cur_code] = symbols[i];
        --cnt_codes[current_len];
        size_t previous_len = current_len;
        if (i == symbols.size() - 1) {
            break;
        }
        while (cnt_codes[current_len] == 0) {
            ++current_len;
        }
        ++current_code;
        current_code <<= static_cast<uint16_t>(current_len - previous_len);
    }
    for (const auto& [code, symbol] : codes) {
        AddCode(root, code, 0, symbol);
    }
}

std::string Decoder::GetFileName(Reader& reader) const {
    std::string file_name;
    bool is_end_name = false;
    while (!is_end_name) {
        std::string current_code;
        bool found = false;
        Trie* node = root;
        for (int j = 0; j < CNT_BIT; ++j) {
            if (reader.ReadBit() == 1) {
                node = node->GetRight();
            } else {
                node = node->GetLeft();
            }
            if (node->IsTerminal()) {
                if (node->GetSymbol() != FILENAME_END) {
                    file_name += static_cast<char>(node->GetSymbol());
                    found = true;
                }
                break;
            }
        }
        if (!found) {
            is_end_name = true;
        }
    }
    return file_name;
}

void Decoder::OutputInFile(Reader& reader, const std::string& file_name) {
    std::ofstream open_file;
    open_file.open(file_name);
    Writer writer(open_file);
    bool is_end_text = false;
    while (!is_end_text) {
        std::string current_code;
        bool found = false;
        Trie* node = root;
        for (int i = 0; i < CNT_BIT; ++i) {
            if (reader.ReadBit()) {
                node = node->GetRight();
            } else {
                node = node->GetLeft();
            }
            if (node->IsTerminal()) {
                if (node->GetSymbol() != ARCHIVE_END && node->GetSymbol() != ONE_MORE_FILE) {
                    writer.WriteChar(static_cast<char>(node->GetSymbol()));
                    found = true;
                } else if (node->GetSymbol() == ARCHIVE_END) {
                    is_end_archive = true;
                }
                break;
            }
        }
        if (!found) {
            is_end_text = true;
        }
    }
    writer.EndWrite();
}
void Decoder::Decode(const std::string& file_name) {
    Reader reader;
    reader.OpenFile(file_name);
    while (!is_end_archive) {
        uint16_t symbols_count = reader.Readuint16T();
        FillCodes(reader, symbols_count);
        std::string file_output_name = GetFileName(reader);
        OutputInFile(reader, file_output_name);
    }
}
