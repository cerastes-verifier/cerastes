// expect: error leak @ L27
// mode: c23, c++20
// twin: tests/memory/pred_loop_beside_instance.c
// Pins: 0069 items 6 and 7
// Pre-registered from record 0069 item 6 and 7, before any run; one error: `leak` at the closing brace: the instance held across the loop is never handed back (no `ensures`); if the positive is re-expected as a false alarm this twin is re-expected with it
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void spin(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}  // <- here
