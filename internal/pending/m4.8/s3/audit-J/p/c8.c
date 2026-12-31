#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one { const int x; int y; };
struct w { struct one *peek; int g; };
void f(struct w *o, struct one *q) CERASTES_REQUIRES(cerastes_owns(*o) && cerastes_reads(*q) && o->peek == q && o->g == 1) CERASTES_ENSURES(cerastes_owns(*o) && cerastes_reads(*q))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(o->g == 0 || cerastes_owns(*o->peek))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
