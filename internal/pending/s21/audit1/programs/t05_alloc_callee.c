#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

int *mk(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
int main(void)
{
  int *q = mk();
  if (q == NULL) { return 0; }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { *q += K[i] - K[i]; i++; }
  CERASTES_CHECK(*q <= 0 || *q > 0);
  free(q);
  return 0;
}
