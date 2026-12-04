// audit C-a: p + i over structures in a loop invariant
#include <cerastes.h>
struct P { int x; int y; };
int walk(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  struct P *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == p + i)                 // L9
  CERASTES_DECREASES(n - i)
  while (i < n) { q++; i++; }
  return 0;
}
