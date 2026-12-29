#include <cerastes.h>
struct pt { int id; int count; };
void f(struct pt *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p, n) && 0 < n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p, n))
{
  struct pt *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == p + i && 0 <= i && i < n)
  CERASTES_DECREASES(n - i)
  while (i < n - 1) {
    c->count = 1;
    i++;
    c = p + i;
  }
}
