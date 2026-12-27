#include <cerastes.h>
int ctz32(unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 31 && ((x >> r) & 1u) == 1u && x % (1u << r) == 0);
unsigned odd_part(unsigned x)
    CERASTES_REQUIRES(x != 0)
    CERASTES_ENSURES(r, r % 2u == 1u)
{
  return x >> ctz32(x);
}
int f_const(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ctz32(8u);
}
