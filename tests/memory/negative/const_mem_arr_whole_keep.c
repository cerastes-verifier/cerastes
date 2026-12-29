// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_whole.c
// Pins: a whole-object lend: `count` is written, and the caller keeps `id` only by the `ensures`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  struct item stock[2];
  int n;
};

static void refill(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->stock[0].count = 3;
}

int main(void)
{
  struct shelf s = {{{5, 6}, {7, 8}}, 0};
  refill(&s);
  CERASTES_CHECK(s.stock[0].id == 5);  // <- here
  return 0;
}
