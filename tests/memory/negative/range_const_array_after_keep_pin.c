// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: PIN until M4.5e1f session 2 (plan item 6): a callee kept part of one element's share of a `const` array, then the whole array is lent to a range reader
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

static const int K[3] = {1, 2, 3};

void lend_const(void)
{
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  int r = peek(K, 3); // <- here
  (void)r;
}
