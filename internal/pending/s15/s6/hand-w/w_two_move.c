#include <cerastes.h>
struct item { const int id; int count; };
int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
    CERASTES_ENSURES(r, r == 3)
{
  struct item a = {1, 0};
  struct item b = {2, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &a || c == &b) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->count = i;
    c = i % 2 ? &a : &b;
    i++;
  }
  return a.id + b.id;
}
