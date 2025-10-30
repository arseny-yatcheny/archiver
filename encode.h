#include "Trie.h"
#include "writer.h"

#include <string>
#include <unordered_map>
#include <vector>

class Encoder {
private:
    bool is_last_file_;

    uint16_t symbols_count_;

    uint16_t max_symbol_code_size_;

    std::string file_name_;

    std::string archive_file_;

    Writer& writer_;

public:
    std::unordered_map<uint16_t, std::string> codes_;  // codes_[symbol] = code_of_symbol

    bool IsLastFile() const;

    Encoder(const std::string& file_name, const std::string& arhcive_file, bool is_last_file, Writer& writer);

    ~Encoder();

    void BuildHaffman();

    void FillCode(Trie* node, std::string current_code = "");

    void RenumerateCodes(Trie* root);

    void EncodeFile(const std::vector<std::pair<uint16_t, std::string>>& canonic_codes);

    std::string StringCode(int x);

    void Encode();
};