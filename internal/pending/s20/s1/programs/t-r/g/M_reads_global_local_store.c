#include <cerastes.h>
#include <stddef.h>
struct S { int n; int m; };
int g;
void f(int *p)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_reads(*p) && g == 5)
    CERASTES_ENSURES(cerastes_reads(g) && cerastes_reads(*p) && g == 5)
{
  struct S s = {0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    i = i + 1;
  }
}
