#include <cerastes.h>
#include <stddef.h>
enum E { E0, E1, E2 };
struct M { char c; long long l; bool b; enum E e; unsigned u; short s; };
CERASTES_PURE bool all(int k, const struct M *p, int m) { return !(0 <= k && k < m) || (p[k].c == 1 && p[k].l == 2 && p[k].b && p[k].e == E1 && p[k].u == 3u && p[k].s == 4); }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct M v[2];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(all, v, i))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { v[i].c = 1; v[i].l = 2; v[i].b = true; v[i].e = E1; v[i].u = 3u; v[i].s = 4; i = i + 1; }
  CERASTES_CHECK(cerastes_forall(all, v, 2));
  v[1].u = 4u;
  CERASTES_CHECK(cerastes_forall(all, v, 2));
  return 0; }
