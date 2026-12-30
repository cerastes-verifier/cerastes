#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct S { int x; int y; };
static const struct S C = {1, 2};
int main(void)
{
  int *m = (int *)malloc(sizeof(int)); if (m == NULL) { return 0; } *m = 5;
  int *q = (int *)&C.y;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { *q = i; i++; }
  free(m);
  return 0;
}
