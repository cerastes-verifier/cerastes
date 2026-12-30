#include <algorithm>
#include <format>
static_assert(sizeof(std::ranges::in_out_result<char, std::formatter<int>>) == 28, "A"); static_assert(sizeof(std::ranges::in_out_result<std::formatter<int>, int>) == 28, "B"); static_assert(sizeof(std::formatter<int>) == 28, "C");
