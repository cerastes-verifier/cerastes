// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/loop_return_frame_void.c
// Pins: the `ensures` says `n <= 3`, true when the loop runs to its end and false at the `return;` inside it (there `i < n` and `i == 3`)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, Part T), before the lowering changes: one error, postcondition, at the marked line
#include <cerastes.h>
#include <stdlib.h>

void probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns_block(q) && n <= 3)
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && i <= 3)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (i == 3) {
      return;  // <- here
    }
    i++;
  }
}
