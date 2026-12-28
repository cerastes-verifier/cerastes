#include <cerastes.h>
enum class Color : unsigned char { red, green };
struct B { int base; };
struct P { Color c; bool f; unsigned short u; long long w; };
CERASTES_PURE bool kept(int k, const P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].c == cerastes_old(p[k].c) && p[k].u == cerastes_old(p[k].u));
}
void good(P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].f = false; p[i].w = 0; ++i; }
}
void bad(P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].c = Color::red; ++i; }
}
