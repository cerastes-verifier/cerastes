// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/ptr_spec_static_neighbours.c
// Pins: 0065 items 1 and 7, question 478 (audit round C-a, finding 3): the swapped twin of the positive's `g + i < g + n`: with i = 1 and n = 3, `g + n < g + i` is false, and the check fails at the check
// Pre-registered from audit round C-a (finding 3), before any run: one check error
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int main(void)
{
  int i = 1;
  int n = 3;
  CERASTES_CHECK(g + n < g + i);  // <- here
  return g[n] - g[i] - 1;
}
