#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int a; int b; };
void eat(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*p));
void look(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*q));
/* a share of p->b is kept each time: p->b may no longer be written after the loop */
void f(struct s *p) CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    eat(&p->a, &p->b);
    p->a = i;
    i = i + 1;
  }
  p->b = 5; // wrong: a share was kept
}
int main(void) { return 0; }
