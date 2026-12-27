#include <cerastes.h>
int clz64(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 63 && (1ull << (63 - r)) <= x &&
                        (unsigned __int128)x < ((unsigned __int128)1 << (64 - r)));
int bit_length(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 1 <= r && r <= 64 && (x >> (r - 1)) == 1ull)
{
  return 64 - clz64(x);
}
int f_const(void)
    CERASTES_ENSURES(r, r == 63)
{
  return clz64(1ull);
}
