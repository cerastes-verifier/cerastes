// expect: rejected cerastes-call_in_annotation @ L23
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2): an instance in a loop invariant
// Pre-registered from record 0069 item 4 (and the plan's section 1: an instance in a loop invariant), before any run; an instance in a loop invariant; record 0069 item 1 (which refusal applies): a predicate named where no instance may stand keeps today's refusal there and is not read by it: `call_in_annotation` at the call, in a loop invariant too, the message naming home M4.5f2
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void f(struct cell *c, int n)
    CERASTES_REQUIRES(cell(c) && 0 <= n)
    CERASTES_ENSURES(cell(c))
{
  int i = 0;
  CERASTES_INVARIANT(cell(c) && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
}
