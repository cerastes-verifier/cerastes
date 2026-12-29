// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_global_owns.c
// Pins: a store to an `id` through a cast under `owns(g)`: the whole-array atom gives the half
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};

static void f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  *(int *)&g[1].id = 9;  // <- here
}

int main(void)
{
  f();
  return 0;
}
