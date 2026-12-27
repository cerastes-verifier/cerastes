#include <algorithm>
constexpr int big[300000] {};
static_assert(std::is_sorted(big, big + 300000));
