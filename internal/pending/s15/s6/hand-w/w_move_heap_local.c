#include <cerastes.h>
#include <stdlib.h>
struct item { const int id; int count; };
void f(struct item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  struct item a = {1, 0};
  struct item *c = p;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == p || c == &a) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    c = i % 2 ? p : &a;
    i++;
  }
}
