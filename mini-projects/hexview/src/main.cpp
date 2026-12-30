#include <array>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: hexview <file>\n";
        return 2;
    }

    std::ifstream file(argv[1], std::ios::binary);
    if (!file) {
        std::cerr << "hexview: cannot open '" << argv[1] << "'\n";
        return 1;
    }

    std::array<unsigned char, 16> bytes{};
    std::size_t offset = 0;
    while (file) {
        file.read(reinterpret_cast<char*>(bytes.data()),
                  static_cast<std::streamsize>(bytes.size()));
        const auto count = static_cast<std::size_t>(file.gcount());
        if (count == 0) break;

        std::cout << std::hex << std::setfill('0') << std::setw(8)
                  << offset << "  ";
        for (std::size_t i = 0; i < bytes.size(); ++i) {
            if (i < count)
                std::cout << std::setw(2) << static_cast<unsigned>(bytes[i]) << ' ';
            else
                std::cout << "   ";
            if (i == 7) std::cout << ' ';
        }

        std::cout << " |";
        for (std::size_t i = 0; i < count; ++i) {
            const auto ch = bytes[i];
            std::cout << (std::isprint(ch) ? static_cast<char>(ch) : '.');
        }
        std::cout << "|\n";
        offset += count;
    }

    if (file.bad()) {
        std::cerr << "hexview: read error\n";
        return 1;
    }
    return 0;
}
