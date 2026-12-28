#include <algorithm>
constexpr char big[300000] {};
static_assert(std::find(big, big + 300000, 1) == big + 300000);
