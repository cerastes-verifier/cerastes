// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_static_neighbours.c
// Pins: 0065 items 1 and 7, question 478 (audit round C-a, finding 3): the off-by-one twin of the positive's `q < g + 2`: q is `g + 1`, so `q < g + 1` is false (the ordering statement is not an equality), and the check fails at the check
// Pre-registered from audit round C-a (finding 3), before any run: one check error. UNSURE: whether `q < g + 1` is folded or refused instead (then the neighbour is not a neighbour: report it)
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int main(void)
{
  int *q = g + 1;
  CERASTES_CHECK(q < g + 1);  // <- here
  *q = 0;
  return g[0] - 1;
}
