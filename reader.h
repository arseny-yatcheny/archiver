#include <cstdint>
#include <string>
#include <unordered_map>
#include <fstream>

class Reader {
public:
    Reader();

    ~Reader();

    void OpenFile(const std::string& name_file);

    uint16_t Readuint16T();

    bool ReadBit();

    std::unordered_map<uint16_t, int> GetCntMap(const std::string& file_name);

    std::ifstream in;

    int lst;

    unsigned char buffer;
};