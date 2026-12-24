#include <cerastes.h>

int probe(int *q)
    CERASTES_REQUIRES(cerastes_owns_block(q))
    CERASTES_ENSURES(r, cerastes_owns_block(q))
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 10)
  CERASTES_DECREASES(10 - i)
  while (i < 10) {
    if (i == 3) {
      return *q;
    }
    i++;
  }
  return 0;
}
