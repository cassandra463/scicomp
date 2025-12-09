
#pragma once

#include <array>
#include <ranges>
#include <cstddef>
#include "cartesian_product.hpp"


inline auto two_d_range(std::size_t first_x, std::size_t last_x,
                        std::size_t first_y, std::size_t last_y) {
    auto range = std::views::cartesian_product(
        std::views::iota(first_x, last_x),
        std::views::iota(first_y, last_y)
    );
    return std::array{range.begin(), range.end()};
}
