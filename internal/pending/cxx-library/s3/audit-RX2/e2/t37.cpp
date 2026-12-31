#include <array>
#include <cerastes.h>
typedef std::array<char, 1'000> A; typedef std::array<char, 0x10u> B; typedef std::array<std::array<int, 3>, 3> C;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
