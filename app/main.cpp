// crc-tool: print CRC-16/CCITT and CRC-32 of each argument (or of stdin).
#include <cstdio>
#include <iostream>
#include <iterator>
#include <string>

#include "crc/crc.hpp"

namespace {

void print(const std::string& label, const std::string& data)
{
    std::printf("%-20s crc16=0x%04X crc32=0x%08X\n", label.c_str(),
                static_cast<unsigned>(crc::crc16_ccitt(data)),
                static_cast<unsigned>(crc::crc32(data)));
}

}  // namespace

int main(int argc, char** argv)
{
    if (argc > 1) {
        for (int i = 1; i < argc; ++i) {
            print(argv[i], argv[i]);
        }
        return 0;
    }
    const std::string input{std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>()};
    print("<stdin>", input);
    return 0;
}
