#include <fstream>
#include <string>
#include <cstdint>

class Writer {
public:
    std::ostream& stream_;

    int cnt_bits;

    unsigned char buf;

    explicit Writer(std::ostream& stream);

    ~Writer();

    void WriteBit(bool bit);

    void WriteNumber(uint16_t number);

    void WriteChar(uint16_t symbol);

    void WriteCode(const std::string& s);

    void EndWrite();
};
