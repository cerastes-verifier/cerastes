#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
struct ga { const int a[2]; };
struct ga gs = {{1, 2}};
void f(void) CERASTES_REQUIRES(cerastes_reads(gs)) CERASTES_ENSURES(cerastes_reads(gs))
{
  struct ga *c = &gs;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*c) /* wrong */)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { i++; }
}
int main(void) { return 0; }
