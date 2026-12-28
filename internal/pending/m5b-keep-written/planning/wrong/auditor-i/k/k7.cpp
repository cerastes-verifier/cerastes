#include <iterator>
#include <ranges>
static_assert(std::ranges::distance(std::views::iota(0, 300000) | std::views::filter([](int){return true;})) == 300000);
