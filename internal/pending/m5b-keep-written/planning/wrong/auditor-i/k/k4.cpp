#include <numeric>
constexpr char big[300000] {};
static_assert(std::accumulate(big, big + 300000, 0) == 0);
