#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one { const int x; int y; };
void f(struct one *q, int *a) CERASTES_REQUIRES(cerastes_live(*q) && cerastes_owns(*a) && *a == 1) CERASTES_ENSURES(cerastes_live(*q) && cerastes_owns(*a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*a == 0 || cerastes_owns(*q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
