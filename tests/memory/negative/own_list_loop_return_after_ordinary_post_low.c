// expect: error postcondition @ L33
// mode: c23, c++20
// twin: tests/memory/own_list_loop_return_after_ordinary.c
// Pins: 0071 items 11 and 12 (the mutation check's new row group, closed by this twin: the `ensures` range's LOWER bound `0 <= r`, which own_list_loop_return_after_ordinary_post_wrong.c's upper-bound violation never exercises): the `return` after the loop returns `found - 1`, which is -1 when the loop did not find its value: one `postcondition` at that `return` (`found` is bounded by the invariant, so no overflow)
// Pre-registered from record 0067 item 2 (viper_mutate: the bound-widened and conjunct-dropped groups of the `0 <= res && res <= 3` row survived), before any run; one error: `postcondition` at the `return`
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
  return found - 1;  // <- here
}
