#include <immintrin.h>
#include <cerastes.h>
int plain(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}
