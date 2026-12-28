// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, structures per leaf: a range over structures is lent after a callee kept part of the share of one leaf of element 1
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
  CERASTES_CHECK(r == p[0].x);
  (void)r;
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
