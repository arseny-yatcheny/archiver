#include "decode.h"

#include <string>
#include "encode.h"

#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    std::string command = argv[1];
    if (command == "-c") {
        std::string archive_name = argv[2];
        std::ofstream open_file;
        open_file.open(archive_name);
        Writer writer(open_file);
        for (int i = 3; i < argc; ++i) {
            Encoder encoder(argv[i], archive_name, i == argc - 1, writer);
            encoder.Encode();
        }
        writer.EndWrite();
    } else if (command == "-d") {
        std::string archive_name = argv[2];
        Decoder decoder;
        decoder.Decode(archive_name);
    } else if (command == "-h") {
        std::cout << "Usage help of " << argv[0] << std::endl;
        std::cout << "------------" << std::endl;
        std::cout << "Options using the command line:" << std::endl;
        std::cout
            << "Use follow line to decode files with names file1, file2, ... and salve result in file archive_name:"
            << std::endl;
        std::cout << "archiver -c archive_name file1 [file2 ...]" << std::endl;
        std::cout << "------------" << std::endl;
        std::cout << "Use follow line to encode files from archive with name archive_name and save encoded files in "
                     "current directory:"
                  << std::endl;
        std::cout << "archiver -d archive_name" << std::endl;
    }
    return 0;
}
