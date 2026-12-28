// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, an element atom whose leaf is an array: `reads(p[i])` over a structure with an array member is lent after a callee kept part of one member cell of element i
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

struct W {
  int a[3];
  int n;
};

int peek_elem(const struct W *p, int i)
    CERASTES_REQUIRES(cerastes_reads(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_reads(p[i]) && r == p[i].n)
{
  return p[i].n;
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const struct W *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  keep_slot(&p[1].a[2]);
  keep_slot(&p[1].a[2]);
  int r = peek_elem(p, 1);
  CERASTES_CHECK(r == p[1].n);
  (void)r;
  (void)n;
}

void owned(struct W *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1)
{
  keep_slot(&p[1].a[2]);
  keep_slot(&p[1].a[2]);
  int r = peek_elem(p, 1);
  CERASTES_CHECK(r == p[1].n);
  (void)r;
  (void)n;
}
