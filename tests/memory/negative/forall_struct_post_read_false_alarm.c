// expect: error division-by-zero @ L21
// mode: c23, c++20
// twin: tests/memory/forall_struct_old.c
// Pins: 0082 item 5 (F1a), a limit older than this part (scalar elements have it too), fail closed, a false alarm and never a proof: a read of the state on return outside a quantifier (`100 / p[0].x` in an `ensures`) is not tied to a quantified `requires` when the `ensures` has no quantifier over that member; the way out is `cerastes_old(p[0].x)` (the twin, function `old_first`)
// Pre-registered before its first run, from the same form over scalar elements on the baseline
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void post_read(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n) && 100 / p[0].x >= 0) // <- here
{
  (void)p;
  (void)n;
}
