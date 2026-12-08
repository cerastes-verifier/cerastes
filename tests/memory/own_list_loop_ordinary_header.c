// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 11's last bullet: an ordinary loop that uses a pointer to a list holder (`s`) without a node dereference or a call of a function that holds a list instance (it only compares `s != NULL`: it never loads the owning member `s->head`, which is the limit own_list_limit_ordinary_loop_loads_head.c, deviation D6) is lowered as today: the pointer's heap place holds its object's cells, the list stays in the frame, and the site and its list instance come out at the `return`
// Pre-registered from record 0071 item 11, before any run; verifies in both modes (an ordinary loop, as today; the case Part C must not turn into a predicate loop). FIRST-RUN CORRECTION by the orchestrator's decision after the il-analyst's diagnosis (il-analyst-c2-report-2.md (b), diag/h2.c): the draft's condition `s->head == NULL` loaded the leaf and reported `lifetime`; `s != NULL` verifies
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_count_empty(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (s != NULL) {
      total++;
    }
    i++;
  }
  return total;
}
