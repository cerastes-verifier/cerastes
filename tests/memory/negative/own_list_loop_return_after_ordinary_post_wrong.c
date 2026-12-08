// expect: error postcondition @ L33
// mode: c23, c++20
// twin: tests/memory/own_list_loop_return_after_ordinary.c
// Pins: 0071 items 11 and 12: the `return` after the loop returns `found + 1`, which is 4 when the loop found its value (outside the `ensures` range `0 <= r && r <= 3`; `found` is bounded by the invariant, so no overflow): one `postcondition` at that `return` (the list rows at the same `return` hold)
// Pre-registered from record 0071 item 12, before any run; one error: `postcondition` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_probe(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= 3)
{
  (void)s;
  int i = 0;
  int found = 0;
  CERASTES_INVARIANT(0 <= i && i <= 10 && 0 <= found && found <= 3)
  CERASTES_DECREASES(10 - i)
  while (i < 10) {
    if (i == 3) {
      found = i;
    }
    i++;
  }
  return found + 1;  // <- here
}
