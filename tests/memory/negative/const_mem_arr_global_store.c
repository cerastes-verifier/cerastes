// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: a store through a cast into a global array's `id` in `main` (`program_start`'s share)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

static struct item g[2] = {{1, 2}, {3, 4}};

int main(void)
{
  g[0].count = 5;
  *(int *)&g[1].id = 9;  // <- here
  return 0;
}
