#include <cerastes.h>
#include <stddef.h>
enum E { E0, E1, E2 };
struct M { char c; long long l; bool b; enum E e; unsigned u; short s; };
CERASTES_PURE bool any(int k, const struct M *p, int m) { return !(0 <= k && k < m) || p[k].c == 1 || p[k].l == 2 || p[k].b || p[k].e == E1 || p[k].u == 3u || p[k].s <= 32767; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ struct M v[2];
  v[0].c = 0; v[0].l = 0; v[0].b = false; v[0].e = E0; v[0].u = 0u; v[0].s = 0;
  v[1].c = 0; v[1].l = 0; v[1].b = false; v[1].e = E0; v[1].u = 0u;
  CERASTES_CHECK(cerastes_forall(any, v, 2));
  return 0; }
