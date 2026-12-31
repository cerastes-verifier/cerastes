#include <array>
#include <cerastes.h>
enum { kMax = 8 }; typedef std::array<int, kMax> A8;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
