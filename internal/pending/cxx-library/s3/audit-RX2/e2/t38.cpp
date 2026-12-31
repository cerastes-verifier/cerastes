#include <bitset>
#include <cstdint>
#include <cerastes.h>
typedef std::bitset<64> B; constexpr std::size_t kBits = 32; typedef std::bitset<kBits> C;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
