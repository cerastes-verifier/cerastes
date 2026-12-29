// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_gmember_owns.c
// Pins: a store to an `id` through a cast under `owns(gs.stock)`, the atom of the member array alone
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

static struct shelf gs = {2, {{1, 2}, {3, 4}}};

static void f(void)
    CERASTES_REQUIRES(cerastes_owns(gs.stock))
    CERASTES_ENSURES(cerastes_owns(gs.stock))
{
  *(int *)&gs.stock[0].id = 9;  // <- here
}

int main(void)
{
  f();
  return 0;
}
