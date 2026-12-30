#include "tinyos/memory.hpp"

#include <cstdlib>
#include <iostream>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

} // namespace

int main() {
    tinyos::PhysicalMemory memory(2);

    require(memory.page_count() == 2, "page count");
    require(memory.used_pages() == 0, "initial used pages");
    require(memory.free_pages() == 2, "initial free pages");

    const auto first = memory.allocate_page();
    const auto second = memory.allocate_page();
    require(first.has_value() && *first == 0, "first allocation");
    require(second.has_value() && *second == 1, "second allocation");
    require(!memory.allocate_page().has_value(), "out-of-memory result");
    require(memory.used_pages() == 2, "used pages after allocation");

    require(!memory.free_page(99), "reject out-of-range free");
    require(memory.free_page(*first), "free allocated page");
    require(!memory.free_page(*first), "reject double free");
    require(!memory.is_allocated(*first), "freed page state");

    const auto reused = memory.allocate_page();
    require(reused.has_value() && *reused == *first, "reuse freed page");
    require(memory.used_pages() == 2, "final used pages");
    require(memory.free_pages() == 0, "final free pages");

    std::cout << "All physical memory tests passed.\n";
    return EXIT_SUCCESS;
}
