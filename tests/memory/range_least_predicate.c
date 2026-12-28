// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3 in a program that declares a predicate (Silicon then runs with --exhaleMode=2): scalars lent after a keeping call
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
  CERASTES_CHECK(r == p[0]);
  (void)r;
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
