// expect: rejected cerastes-unsupported_annotation @ L34
// expect: rejected cerastes-unsupported_annotation @ L39
// mode: c23, c++20
// twin: tests/memory/pure_global_quantified.c
// Pins: 0082 items 7 and 10 (F3), M8, one refused form per function: a named global array as the argument of a pure function whose quantified requires reads `*a` (`deref_callee`) (`a[r]` at an index the binder does not name is refused here today and lifted by Commit 6, so no row pins it; a pure function cannot pass `a + 1` or `&a[1]`: its requires takes no address arithmetic, record 0065 item 1); and a global array for a parameter that the function names in no atom and does not read through (`unnamed`)
// Pre-registered from record 0082 items 7 and 10 (F3), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool star(int i, const int *a)
{
  return !(0 <= i && i < 4) || a[i] >= *a;
}

CERASTES_PURE int by_star(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(star, a))
{
  return a[0];
}

CERASTES_PURE int pick([[maybe_unused]] const int *a, int x)
{
  return x;
}

int g[4];

void deref_callee(void)
    CERASTES_REQUIRES(cerastes_reads(g) && by_star(g, 4) >= 0) // <- deref
{
}

void unnamed(void)
    CERASTES_REQUIRES(cerastes_reads(g) && pick(g, 0) == 0) // <- unnamed
{
}
