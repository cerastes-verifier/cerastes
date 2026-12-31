#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
struct one { const int x; int y; };
void f(struct one *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q))
{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i > 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (i == 0) { look(&c->x); eat(&c->x); } i++; }
} /* wrong: a share of x was kept */
int main(void) { return 0; }
