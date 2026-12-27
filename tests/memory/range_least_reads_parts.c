// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, the array parts of a `reads` structure: a structure with an array member is lent after a callee kept part of one member cell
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
  CERASTES_CHECK(r == s->n);
  (void)r;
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
