// expect: error permission @ L54
// mode: c23, c++20
// twin: tests/memory/range_least_member_array.c
// Pins: an element of the range is given away whole (`take`) before the lend, after a keeping call: the least share is nothing, so the lend fails at the call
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

// takes its cell whole and gives back the liveness cell only
void take(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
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
  take(&p[2].a[1]);
  int r = peek_w(p, n); // <- here
  CERASTES_CHECK(r == p[0].n);
  (void)r;
}
