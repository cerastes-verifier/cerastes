#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

CERASTES_PREDICATE bool P(const int *p) { return cerastes_reads(*p); }
void kp(const int *p) CERASTES_REQUIRES(P(p)) { (void)p; }
int main(void)
{
  const int *q = &K[1];
  CERASTES_FOLD(P(q));
  kp(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { int t = K[i]; (void)t; i++; }
  return 0;
}
