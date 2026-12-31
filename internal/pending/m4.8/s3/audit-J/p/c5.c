#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct arr { const int t[2]; int y; };
void f(struct arr *q, int *a, int n) CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 1 && a[0] == 1) CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  struct arr *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns(*c))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
int main(void) { return 0; }
