#include <cerastes.h>
int ffs32(int x)
    CERASTES_ENSURES(r, 0 <= r && r <= 32 && (x == 0 ? r == 0 : r >= 1 && ((x >> (r - 1)) & 1) == 1 && (x & ((1u << (r - 1)) - 1u)) == 0));
int lowest_index(int nsubs)
    CERASTES_REQUIRES(nsubs != 0)
    CERASTES_ENSURES(r, 0 <= r && r <= 31)
{
  return ffs32(nsubs) - 1;
}
