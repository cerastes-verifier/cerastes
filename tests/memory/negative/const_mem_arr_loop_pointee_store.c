// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_loop_places.c
// Pins: a loop body writes `id` through a cast in the member array of a pointee held with `owns(*s)`
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

struct shelf {
  int n;
  struct item stock[2];
};

static void pointee_loop(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *(int *)&s->stock[i].id = 9;  // <- here
    i++;
  }
}

int main(void)
{
  struct shelf s = {2, {{1, 2}, {3, 4}}};
  pointee_loop(&s);
  return 0;
}
