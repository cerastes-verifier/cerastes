// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_local.c
// Pins: a wrong value of `id` behind a call that reads the element
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static int get(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->id)
{
  return p->id;
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  int r = get(&a[1]);
  CERASTES_CHECK(r == 1);  // <- here
  return 0;
}
