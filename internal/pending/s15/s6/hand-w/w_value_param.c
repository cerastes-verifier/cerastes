#include <cerastes.h>
struct item { const int id; int count; };
void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->id == 4 && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == 4)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p->count = i;
    i++;
  }
}
