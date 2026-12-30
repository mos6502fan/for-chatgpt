#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace tinyos {

class PhysicalMemory {
public:
    static constexpr std::size_t page_size = 4096;

    explicit PhysicalMemory(std::size_t page_count);

    [[nodiscard]] std::optional<std::size_t> allocate_page();
    [[nodiscard]] bool free_page(std::size_t page_id);
    [[nodiscard]] bool is_allocated(std::size_t page_id) const;
    [[nodiscard]] std::size_t page_count() const noexcept;
    [[nodiscard]] std::size_t used_pages() const noexcept;
    [[nodiscard]] std::size_t free_pages() const noexcept;

private:
    std::vector<bool> allocated_;
    std::size_t used_{0};
};

} // namespace tinyos
