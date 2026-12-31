#include <cerastes.h>
struct item { int count; int value; };
CERASTES_PURE bool value_kept(int i, const struct item *p, int n) { return !(0 <= i && i < n) || p[i].value == cerastes_old(p[i].value); }
void other(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q)) { *q = 0; }
/* a write through a plain pointer still forgets the member */
void h(struct item *p, int n, int *q) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns(*q) && cerastes_forall(value_kept, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i)
  while (i < n) { *q = i; i = i + 1; }
}
