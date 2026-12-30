#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: brainfuck <program.bf>\n";
        return 2;
    }

    std::ifstream input_file(argv[1], std::ios::binary);
    if (!input_file) {
        std::cerr << "brainfuck: cannot open '" << argv[1] << "'\n";
        return 1;
    }
    const std::string code{std::istreambuf_iterator<char>(input_file), {}};

    std::vector<std::size_t> jumps(code.size(), 0);
    std::vector<std::size_t> stack;
    for (std::size_t i = 0; i < code.size(); ++i) {
        if (code[i] == '[') {
            stack.push_back(i);
        } else if (code[i] == ']') {
            if (stack.empty()) {
                std::cerr << "brainfuck: unmatched ']' at byte " << i << '\n';
                return 1;
            }
            const auto open = stack.back();
            stack.pop_back();
            jumps[open] = i;
            jumps[i] = open;
        }
    }
    if (!stack.empty()) {
        std::cerr << "brainfuck: unmatched '[' at byte " << stack.back() << '\n';
        return 1;
    }

    constexpr std::size_t cell_count = 30000;
    constexpr std::size_t step_limit = 10'000'000;
    std::array<unsigned char, cell_count> cells{};
    std::size_t pointer = 0;
    std::size_t steps = 0;

    for (std::size_t pc = 0; pc < code.size(); ++pc) {
        if (++steps > step_limit) {
            std::cerr << "\nbrainfuck: instruction limit exceeded\n";
            return 1;
        }
        switch (code[pc]) {
        case '>':
            if (++pointer == cell_count) {
                std::cerr << "\nbrainfuck: data pointer moved past tape\n";
                return 1;
            }
            break;
        case '<':
            if (pointer == 0) {
                std::cerr << "\nbrainfuck: data pointer moved before tape\n";
                return 1;
            }
            --pointer;
            break;
        case '+': ++cells[pointer]; break;
        case '-': --cells[pointer]; break;
        case '.': std::cout.put(static_cast<char>(cells[pointer])); break;
        case ',' : {
            const int ch = std::cin.get();
            cells[pointer] = ch == EOF ? 0 : static_cast<unsigned char>(ch);
            break;
        }
        case '[':
            if (cells[pointer] == 0) pc = jumps[pc];
            break;
        case ']':
            if (cells[pointer] != 0) pc = jumps[pc];
            break;
        default: break;
        }
    }
    return 0;
}
