// expect: error lifetime @ L27
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_header.c
// Pins: 0071 'Listed limits' (deviation D6, home M4.5f5: item 11's last bullet holds for an ordinary loop that does not load the list leaf; il-analyst-c2-report-2.md (b), diag/ordinary_header.vpr): an ordinary loop that LOADS `s->head` (a read of the owning member that holds a list) reports `lifetime` at the read: the head node's liveness cell stays in the frame, held beside the list instance, and an ordinary loop carries only the places it uses; a FALSE ALARM (fails closed; a non-list owning leaf passes: diag/b1.c, and so does the loop that only reads `s`: the twin)
// Pre-registered from the orchestrator's decision after il-analyst-c2-report-2.md (b), before any rerun; one error: `lifetime` at the read of `s->head` (the first draft of own_list_loop_ordinary_header.c gave exactly it)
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
    if (s->head == NULL) {  // <- here
      total++;
    }
    i++;
  }
  return total;
}
