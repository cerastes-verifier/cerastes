// audit C-d item 5: the same shape over a scalar pointee (one short at line 6) and its corrected twin (line 7 of ok)
#include <cerastes.h>
void set(int *p, int i, int v) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(p[i]) && p[i] == v) { p[i] = v; }
int use_elem(int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  set(q, n, 9);
  return 0;
}
int ok(int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n) CERASTES_ENSURES(r, cerastes_owns_range(q, n) && q[n - 1] == 9)
{
  set(q, n - 1, 9);
  return 0;
}
