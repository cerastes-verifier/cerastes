#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one { const int x; int y; };
void f(struct one *q, struct one *z) CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_reads(*z) && q->x == 1) CERASTES_ENSURES(cerastes_owns(*q) && cerastes_reads(*z))
{
  struct one *c = q;
  struct one *d = z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(q->x == 0 || cerastes_owns(*d))
  CERASTES_INVARIANT(cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
