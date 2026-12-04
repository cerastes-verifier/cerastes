// audit C-a item 6: a read through q + 1 in a loop invariant
#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
void r27(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_ENSURES(cerastes_owns_range(p, n)) {
  int *q = p + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && *(q + 1) == 0)
  CERASTES_DECREASES(n - i)
  while (i < n) { i++; }
}
