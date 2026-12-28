#include <algorithm>
constexpr int big[300000] {};
static_assert(std::max_element(big, big + 300000) == big);
