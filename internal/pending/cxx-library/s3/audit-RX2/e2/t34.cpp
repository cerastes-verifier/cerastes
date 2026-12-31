#include <array>
#include <limits>
#include <cerastes.h>
typedef std::array<int, std::numeric_limits<unsigned char>::max()> A;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
