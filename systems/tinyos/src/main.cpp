#include "tinyos/memory.hpp"

#include <charconv>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void print_help() {
    std::cout
        << "TinyOS kernel monitor (simulation)\n"
        << "Commands:\n"
        << "  help          Show this help\n"
        << "  mem           Show physical page usage\n"
        << "  alloc         Allocate one 4 KiB page\n"
        << "  free <id>     Release an allocated page\n"
        << "  clear         Clear the console view\n"
        << "  exit          Quit the monitor\n";
}

} // namespace

int main() {
    tinyos::PhysicalMemory memory(256);
    std::string line;

    std::cout << "TinyOS Lab v0.1.0\n"
              << "Simulated memory: " << memory.page_count()
              << " pages (" << memory.page_count() * tinyos::PhysicalMemory::page_size
              << " bytes)\nType 'help' for commands.\n";

    while (std::cout << "tinyos> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;

        if (command.empty()) {
            continue;
        }
        if (command == "help") {
            print_help();
        } else if (command == "mem") {
            std::cout << "Pages: " << memory.page_count()
                      << " | used: " << memory.used_pages()
                      << " | free: " << memory.free_pages()
                      << " | page size: " << tinyos::PhysicalMemory::page_size
                      << " bytes\n";
        } else if (command == "alloc") {
            const auto page = memory.allocate_page();
            if (page) {
                std::cout << "Allocated page " << *page << "\n";
            } else {
                std::cout << "Out of physical pages\n";
            }
        } else if (command == "free") {
            std::string value;
            input >> value;
            std::size_t page_id{};
            const auto result = std::from_chars(
                value.data(), value.data() + value.size(), page_id);
            if (value.empty() || result.ec != std::errc{} ||
                result.ptr != value.data() + value.size()) {
                std::cout << "Usage: free <page-id>\n";
            } else if (memory.free_page(page_id)) {
                std::cout << "Released page " << page_id << "\n";
            } else {
                std::cout << "Invalid or unused page id\n";
            }
        } else if (command == "clear") {
            std::cout << std::string(40, '\n');
        } else if (command == "exit") {
            break;
        } else {
            std::cout << "Unknown command. Type 'help'.\n";
        }
    }

    std::cout << "TinyOS monitor stopped.\n";
    return 0;
}
