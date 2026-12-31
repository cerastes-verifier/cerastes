// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/loop_global_array_part_scalar.c
// Pins: a structure global of which the function holds only the array part, a scalar member beside it (record 0085 item 1): the loop takes the liveness of the key and the range place of the part, and nothing for the scalar; the loop writes the scalar member, which the function does not hold
#include <cerastes.h>

struct s {
  int n;
  int a[4];
};

struct s gs;

int f(void)
    CERASTES_REQUIRES(cerastes_owns(gs.a))
    CERASTES_ENSURES(r, cerastes_owns(gs.a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    gs.n = i;
    i++;
  }
  return 0;
}
