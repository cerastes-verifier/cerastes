// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/range_least_scalars.c
// Pins: a callee that writes through the lent range: after a keeping call, `set_all` needs write on every slot and slot 1 holds half: the owned lend fails at the call, the least statement lends nothing more
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void set_all(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  p[0] = 0;
}

void write_after_keep(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
{
  keep_slot(&p[1]);
  set_all(p, n); // <- here
}
