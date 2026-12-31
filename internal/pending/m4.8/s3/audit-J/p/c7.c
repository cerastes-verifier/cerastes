#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one { const int x; int y; };
void f(struct one *q) CERASTES_REQUIRES(cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*q))
{
  int a[2] = {1, 0};
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && a[0] == 1)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  a[1] = a[0];
}
int main(void) { return 0; }
