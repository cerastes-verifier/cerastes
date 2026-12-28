#include <algorithm>
constexpr char big[300000] {};
static_assert(std::count(big, big + 300000, 0) == 300000);
