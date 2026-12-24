// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 11 and 12 (the carried lint item: the end rows of a function whose `ensures` hands back a list, beside an ordinary loop): the loop neither uses `s` nor holds a list instance, so it is ordinary and carries no place of `s`; it only records the value, and the `return` AFTER the loop meets the function's end rows: the fold on demand of `s->head`'s list and the leak row with the exemption by the leaf's value. own_list_loop_return_in_ordinary.c is the same function returning from inside the loop (reported until S12)
// Pre-registered from record 0071 items 8 and 12 and the carried lint item (A-2 S3, `lint_loop_row_presence`), before any run (the first draft returned INSIDE the loop and was moved to what is now own_list_loop_return_in_ordinary.c by the orchestrator's decision after il-analyst-c2-report-2.md (c)); verifies in both modes (UNSURE: the lint must accept the encoder's own output; the tests run the verifier only)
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
  return found;
}
