#include <cerastes.h>
int ctz64(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 63 && ((x >> r) & 1ull) == 1ull && x % (1ull << r) == 0);
unsigned long long odd_part(unsigned long long x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, r % 2ull == 1ull)
{
  return x >> ctz64(x);
}
int f_const(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ctz64(8ull);
}
