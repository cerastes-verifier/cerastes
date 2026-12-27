// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 5, `*d = *s` through two pointers (the call of the copy stands under `d != s`): after a callee kept part of one element's share of the source, the copy takes the least share over the member
// Pre-registered from record 0081 item 5 before its first run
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

void copy(struct B *d, const struct B *s)
    CERASTES_REQUIRES(cerastes_owns(*d) && cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_owns(*d))
{
  keep_slot(&s->a[2]);
  *d = *s;
  CERASTES_CHECK(d->a[2] == s->a[2] && d->a[0] == s->a[0] && d->n == s->n);
}
