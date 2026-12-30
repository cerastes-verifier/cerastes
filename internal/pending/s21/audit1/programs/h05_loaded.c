#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct B { int *buf; int n; };
int main(void)
{
  struct B b;
  b.buf = (int *)malloc(sizeof(int));
  if (b.buf == NULL) { return 0; }
  *b.buf = 0;
  int *q = b.buf;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { *q = K[i]; i++; }
  CERASTES_CHECK(*q >= 0 || *q < 0);
  free(b.buf);
  return 0;
}
