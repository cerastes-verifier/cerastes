// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/range_least_offset.c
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

void borrowed(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 3)
{
  keep_slot(&p[2]);
  keep_slot(&p[2]);
  int r = peek(&p[1], n - 1);
  CERASTES_CHECK(n < 3); // <- here
}

void owned(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3)
{
  keep_slot(&p[2]);
  keep_slot(&p[2]);
  int r = peek(&p[1], n - 1);
  CERASTES_CHECK(r == p[1]);
  (void)r;
}
