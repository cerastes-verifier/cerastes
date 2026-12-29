#include <cerastes.h>
struct in { const int a[3]; int m; };
struct outer { struct in k; int n; };
int f(struct outer q)
{
  struct outer o = {{{1, 2, 3}, 0}, 0};
  struct in *c = &o.k;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &o.k || c == &q.k) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c->m = i;
    c = i % 2 ? &o.k : &q.k;
    i++;
  }
  return 0;
}
