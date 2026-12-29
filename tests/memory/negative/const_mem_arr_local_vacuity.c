// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_local.c
// Pins: vacuity: after the freeze and a lend, `check(false)` still fails
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static void set(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->id == cerastes_old(p->id))
{
  p->count = 0;
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  set(&a[0]);
  set(&a[1]);
  CERASTES_CHECK(false);  // <- here
  return 0;
}
