#include <cerastes.h>
#include <stddef.h>
struct T { int a; int b; };
struct I { bool used; int v; struct T t; };
// guard read under old; claims v kept only where the entry flag was set; the loop clears the flag of every element and writes v where the current flag is unset
CERASTES_PURE bool kept_if(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !cerastes_old(p[k].used) || p[k].v == cerastes_old(p[k].v);
}
void good(struct I *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_if, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_if, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].t.a = 0; p[i].t.b = p[i].v; i = i + 1; }
}
// wrong: the loop writes v where the flag IS set
void bad(struct I *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_if, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i].used) { p[i].v = 0; } i = i + 1; }
}
