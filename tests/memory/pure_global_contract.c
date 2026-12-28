// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 7 and 10 (F3): a named global array as the argument of a pure function applied in the requires and the ensures of an ordinary function, the callee with its own reads_range; `applied` is F-2's row of global_array_reject_expressions.c, now a positive
// Pre-registered from record 0082 items 7 and 10 (F3), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

int g[4];

void applied(void)
    CERASTES_REQUIRES(cerastes_owns(g) && first(g, 4) <= 1000)
    CERASTES_ENSURES(cerastes_owns(g))
{
}

int head(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(g, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(g) && r == first(g, 4) && r >= 0)
{
  return g[0];
}

void set_head(int v)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && first(g, 4) == v)
{
  g[0] = v;
}

int use(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 3)
{
  set_head(3);
  return head();
}
