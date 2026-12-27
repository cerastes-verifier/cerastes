// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/struct_array_copy_after_keep_global.c
// Pins: a false check after the copy of a global structure: the least statement cuts no path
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
  CERASTES_CHECK(t.n == 0); // <- here
  return t.a[0];
}
