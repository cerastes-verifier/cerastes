#include <atomic>
#include <cstdint>
#include <vector>
#include <cerastes.h>
using A = std::atomic<std::uint64_t>; using B = std::vector<std::byte>; using C = std::atomic<bool>; using D = std::atomic<int*>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
