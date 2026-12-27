#include <ranges>
#include <algorithm>
static_assert(std::ranges::count(std::views::iota(0, 300000), 5) == 1);
