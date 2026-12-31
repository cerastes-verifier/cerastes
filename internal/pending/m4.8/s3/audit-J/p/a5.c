#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int a; int b; };
void eat(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*p));
int f(struct s *p) CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_reads(p->b)) CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_reads(p->b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    p->a = p->b;
    eat(&p->a, &p->b);
    p->a = i;
    i = i + 1;
  }
  return 0;
} // wrong: reads(p->b) is not given back whole
int main(void) { return 0; }
