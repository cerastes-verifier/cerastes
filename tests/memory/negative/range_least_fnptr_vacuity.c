// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/range_least_fnptr.c
// Pins: a false check after the lend, under a `requires` that makes the range non-empty: the least statement cuts no path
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

// the contract type gives nothing back: a contract with no body may not promise a permission its requires did not take (decision 0052 item 2a)
typedef void keep_fn(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x));

// a kept share of a byte takes the liveness share with it, so the caller holds a second share of the block's liveness (`live(q)`); without it the lend's liveness term
// would shrink with the kept slot and no row would need the least
void through_pointer(keep_fn *k, const int *p, int n, const int *q)
    CERASTES_REQUIRES(k != NULL && cerastes_reads_range(p, n) && cerastes_live(q) && q == p && n > 1)
{
  (void)q;
  k(&p[1]);
  k(&p[1]);
  int r = peek(p, n);
  CERASTES_CHECK(n < 2); // <- here
  (void)r;
}

void pass_it(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  through_pointer(keep_slot, p, n, p);
}
