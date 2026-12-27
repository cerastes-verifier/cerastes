// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, an array-member leaf: a range over structures with an array member is lent after a callee kept part of one member cell of element 1
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

struct W {
  int a[3];
  int n;
};

int peek_w(const struct W *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0].n)
{
  (void)n;
  return p[0].n;
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const struct W *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2)
{
  keep_slot(&p[1].a[2]);
  keep_slot(&p[1].a[2]);
  int r = peek_w(p, n);
  CERASTES_CHECK(r == p[0].n);
  (void)r;
}

void owned(struct W *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
{
  keep_slot(&p[1].a[2]);
  keep_slot(&p[1].a[2]);
  int r = peek_w(p, n);
  CERASTES_CHECK(r == p[0].n);
  (void)r;
}
