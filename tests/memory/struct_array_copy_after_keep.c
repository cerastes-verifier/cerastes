// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 5: a callee keeps part of one element's share of an array member, then the whole structure is copied (the copy's share is the least over the member)
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int first(const struct B *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->a[1]);
  struct B t = *s;
  return t.a[0];
}
