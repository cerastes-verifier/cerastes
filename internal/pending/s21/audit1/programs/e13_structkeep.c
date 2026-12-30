#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
void keepc(const char *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
{ (void)x; }
static const int K[4] = {1, 2, 3, 4};

struct S { int n; int a[3]; };
static const struct S C = {3, {5, 6, 7}};
void ks(const struct S *p)
    CERASTES_REQUIRES(cerastes_reads(p->a))
{ (void)p; }
int main(void)
{
  ks(&C);
  int i = 0; int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < C.n) { s = C.a[i]; i++; }
  return s - s;
}
