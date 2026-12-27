// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_nested.c
// Pins: a false check after the copy of the outer structure: the least statement cuts no path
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
  CERASTES_CHECK(t.k == 0); // <- here
  return t.in.a[0];
}
