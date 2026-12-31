#include <vector>
#include <ranges>
#include <utility>
#include <cerastes.h>
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::ranges::iterator_t<decltype(std::declval<std::vector<int>&>())>); }
