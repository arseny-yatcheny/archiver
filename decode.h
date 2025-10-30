#include "reader.h"
#include "Trie.h"

#include <cstdint>
#include <string>
#include <vector>

class Decoder {
public:
    Decoder();

    ~Decoder();

    void ClearTree(Trie* node);

    void Decode(const std::string& file_name);

    std::vector<uint16_t> GetSymbols(Reader& reader, uint16_t symbols_count);

    void FillCodes(Reader& reader, uint16_t symbols_count);

    std::string GetFileName(Reader& reader) const;

    std::string StringCode(int x);

    void OutputInFile(Reader& reader, const std::string& file_name);

    void AddCode(Trie* current_node, const std::string& code, size_t cur_pointer, uint16_t symbol);

    Trie* root;

    bool is_end_archive;
};