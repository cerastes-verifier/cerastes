#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
struct one { const int x; };
void f(struct one *s, struct one *t, int g) CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*t)) CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*t))
{
  struct one *c = s;
  int i = 0;
  int on = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(on == (i > 0))
  CERASTES_INVARIANT(on == 0 || cerastes_owns(*c) /* wrong from the second iteration */)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { c = t; on = 1; i++; }
}
int main(void) { return 0; }
