// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep.c
// Pins: a false check after the copy: the least statement cuts no path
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
  CERASTES_CHECK(t.n == 0); // <- here
  return t.a[0];
}
