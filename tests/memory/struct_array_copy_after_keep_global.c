// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 5, a global source (two named objects: the call of the copy stands unguarded): after a callee kept part of one element's share, the global structure is copied
// Pre-registered from record 0081 item 5 before its first run
#include <cerastes.h>
#include <stddef.h>

struct B {
  int a[4];
  int n;
};

static struct B gb;

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

int from_global(void)
    CERASTES_REQUIRES(cerastes_reads(gb))
{
  keep_slot(&gb.a[1]);
  struct B t = gb;
  CERASTES_CHECK(t.a[1] == gb.a[1]);
  return t.a[0];
}
