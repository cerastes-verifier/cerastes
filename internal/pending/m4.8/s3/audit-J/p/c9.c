#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct arr { const int t[2]; int y; };
void f(struct arr *q, int g) CERASTES_REQUIRES(cerastes_reads(*q) && g == 1) CERASTES_ENSURES(cerastes_reads(*q))
{
  struct arr *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(g == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
