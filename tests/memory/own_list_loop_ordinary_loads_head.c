// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 13 (D6; the program of the retired pin negative/own_list_limit_ordinary_loop_loads_head.c, whose form now verifies): an ORDINARY loop that loads the link leaf `s->head` of a `requires` block site whose structure has exactly one link leaf: the loop carries a liveness-only place for the head node's block (the entry snapshot `eb := s->head` guarded as item 12's, the liveness cell's amount, the invariant `eb != null ==> acc(<that cell>, kl)` under the alias guards, the not-lost row at the back edge); no token, no cell, no instance: the list stays in the frame and comes out at the `return`
// Pre-registered from record 0073 item 13 and F3, before any run; verifies in both modes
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
    if (s->head == NULL) {
      total++;
    }
    i++;
  }
  return total;
}
