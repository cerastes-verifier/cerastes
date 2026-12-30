#include <array>
#include <cerastes.h>
typedef std::array<int, (3)> A;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
