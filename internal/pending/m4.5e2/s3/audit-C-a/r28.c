// audit C-a item 6: a read through q - 1 in a loop invariant; and (q + 1)->x
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r28(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_ENSURES(cerastes_owns_range(p, n)) {
  struct P *q = p + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (q - 1)->x == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
}
