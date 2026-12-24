// expect: error postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_three.c
// Pins: only the second of the three returns is wrong: 15 is past the `ensures` bound 10, and the error stands at that `return`
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && 0 <= r && r <= 10)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return 3;
    }
    if (i == 5) {
      return 15;  // <- here
    }
    i++;
  }
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n)
  CERASTES_DECREASES(n - j)
  while (j < n) {
    if (j == 2) {
      return 2;
    }
    j++;
  }
  return 0;
}
