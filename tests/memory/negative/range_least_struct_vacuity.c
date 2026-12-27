// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/range_least_struct.c
// Pins: a false check after the lend, under a `requires` that makes the range non-empty: the least statement cuts no path
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int peek_s(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].x)
{
  (void)n;
  return p[0].x;
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2)
{
  keep_slot(&p[1].y);
  keep_slot(&p[1].y);
  int r = peek_s(p, n);
  CERASTES_CHECK(n < 2); // <- here
}

void owned(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
{
  keep_slot(&p[1].y);
  keep_slot(&p[1].y);
  int r = peek_s(p, n);
  CERASTES_CHECK(r == p[0].x);
  (void)r;
}
