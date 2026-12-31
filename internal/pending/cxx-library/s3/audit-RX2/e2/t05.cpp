#include <array>
#include <cerastes.h>
typedef std::array<unsigned char, 2 * 16> A32;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
