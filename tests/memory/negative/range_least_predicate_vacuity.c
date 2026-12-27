// expect: error check @ L43
// mode: c23, c++20
// twin: tests/memory/range_least_predicate.c
// Pins: a false check after the lend, under a `requires` that makes the range non-empty: the least statement cuts no path
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PREDICATE bool cell(int *q)
{
  return cerastes_owns_block(q);
}

void use_cell(int *q)
    CERASTES_REQUIRES(cell(q))
    CERASTES_ENSURES(cell(q))
{
  (void)q;
}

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
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2)
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  int r = peek(p, n);
  CERASTES_CHECK(n < 2); // <- here
}

void owned(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  int r = peek(p, n);
  CERASTES_CHECK(r == p[0]);
  (void)r;
}
