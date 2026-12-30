#include <array>
#include <cerastes.h>
constexpr int N = 4; typedef std::array<int, N> A4;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
