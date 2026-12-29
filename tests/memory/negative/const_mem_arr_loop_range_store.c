// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_loop_places.c
// Pins: a loop body writes `id` through a cast in the range of an `owns_range` parameter
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static void range_loop(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *(int *)&p[i].id = 9;  // <- here
    i++;
  }
}

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  range_loop(a);
  return 0;
}
