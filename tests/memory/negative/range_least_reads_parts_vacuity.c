// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/range_least_reads_parts.c
// Pins: a false check after the lend, under a `requires` that makes the range non-empty: the least statement cuts no path
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

int total(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == s->n)
{
  return s->n;
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->a[1]);
  keep_slot(&s->a[1]);
  int r = total(s);
  CERASTES_CHECK(s->n == 7); // <- here
}

void owned(struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
{
  keep_slot(&s->a[1]);
  keep_slot(&s->a[1]);
  int r = total(s);
  CERASTES_CHECK(r == s->n);
  (void)r;
}
