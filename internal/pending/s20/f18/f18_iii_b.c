// F18 (iii-b): a pointer local that the loop reassigns, then *pk and pk[1] after the loop.
#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3))
{
  int *pk = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pk == p)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    pk = p;
    i++;
  }
  int s = *pk;
  int t = pk[1];
  return (s - s) + (t - t);
}
