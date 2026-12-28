#include <algorithm>
constexpr int big[300000] {};
static_assert(std::equal(big, big + 299999, big + 1));
