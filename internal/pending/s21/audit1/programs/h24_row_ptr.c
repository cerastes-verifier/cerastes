#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

static const int R[2][3] = {{1, 2, 3}, {4, 5, 6}};
int main(void)
{
  int *m = (int *)malloc(sizeof(int)); if (m == NULL) { return 0; } *m = 5;
  const int *q = &R[1][2];
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = *q; *m = t; i++; }
  free(m);
  return t - t;
}
