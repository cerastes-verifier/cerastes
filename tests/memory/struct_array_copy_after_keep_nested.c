// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 5, an array member of a nested structure: after a callee kept part of one element's share, the outer structure is copied
// Pre-registered from record 0081 item 5 before its first run
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

struct O {
  struct B in;
  int k;
};

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int nested(const struct O *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
{
  keep_slot(&s->in.a[3]);
  struct O t = *s;
  CERASTES_CHECK(t.in.a[3] == s->in.a[3]);
  return t.in.a[0];
}
