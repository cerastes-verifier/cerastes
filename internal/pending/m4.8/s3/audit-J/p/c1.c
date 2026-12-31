#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct one { const int x; int y; };
/* the function holds only the claim's negation: q is not owned; a[0] == 1 so the clause claims owns(*q) */
void f(struct one *q, int *a) CERASTES_REQUIRES(cerastes_owns(*a) && *a == 1) CERASTES_ENSURES(cerastes_owns(*a))
{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(*a == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
