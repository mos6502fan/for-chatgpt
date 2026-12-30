#include "tinyos/memory.hpp"

namespace tinyos {

PhysicalMemory::PhysicalMemory(const std::size_t page_count)
    : allocated_(page_count, false) {}

std::optional<std::size_t> PhysicalMemory::allocate_page() {
    for (std::size_t i = 0; i < allocated_.size(); ++i) {
        if (!allocated_[i]) {
            allocated_[i] = true;
            ++used_;
            return i;
        }
    }
    return std::nullopt;
}

bool PhysicalMemory::free_page(const std::size_t page_id) {
    if (page_id >= allocated_.size() || !allocated_[page_id]) {
        return false;
    }

    allocated_[page_id] = false;
    --used_;
    return true;
}

bool PhysicalMemory::is_allocated(const std::size_t page_id) const {
    return page_id < allocated_.size() && allocated_[page_id];
}

std::size_t PhysicalMemory::page_count() const noexcept {
    return allocated_.size();
}

std::size_t PhysicalMemory::used_pages() const noexcept {
    return used_;
}

std::size_t PhysicalMemory::free_pages() const noexcept {
    return allocated_.size() - used_;
}

} // namespace tinyos
