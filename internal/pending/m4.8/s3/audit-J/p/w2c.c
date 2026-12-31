#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
struct ga { const int a[2]; };
int main(void)
{
  struct ga s = {{1, 2}};
  struct ga t = {{3, 4}};
  eatr(t.a, 2);
  struct ga *c = &s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*c) /* wrong from the second iteration on */)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { c = &t; i++; }
  return 0;
}
