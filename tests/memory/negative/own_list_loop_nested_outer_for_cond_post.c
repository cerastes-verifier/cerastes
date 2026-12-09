// expect: error postcondition @ L39
// mode: c23, c++20
// twin: tests/memory/own_list_loop_nested_outer_for_cond.c
// Pins: 0073 item 13 as widened (item 3; n10) (the error twin of own_list_loop_nested_outer_for_cond.c): the weakened postcondition `r < k` (the head may be NULL at every iteration, so `total` reaches `k`): one `postcondition` at the `return`
// Pre-registered from record 0073 item 13 as amended for item 3 and re-read L-2 (n10), before any run; one error at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_count_nested(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r < k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  for (; i < k && s->head == NULL; i++) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2 && 0 <= i && i < k && 0 <= total && total <= i)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (s->head == NULL) {
        j++;
      } else {
        j++;
      }
    }
    total++;
  }
  return total;  // <- here
}
