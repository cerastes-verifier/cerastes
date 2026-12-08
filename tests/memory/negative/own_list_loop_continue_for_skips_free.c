// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_loop_continue_for.c
// Pins: 0071 items 8 and 12 (Audit C SF2, probe t1.c T4): the `for` loop of own_list_loop_continue_for.c whose `continue` branch skips the `free`: the back edge (through the step `k++`) meets the leak row: `leak`, reported at the start of the loop statement (both invariants and the `for` on one line, as in own_list_loop_continue_skips_free.c, so that the line is the same in C23 and C++)
// Pre-registered: record 0071 items 8 and 12, before any run; one error: `leak` at the `for` line (FIRST-RUN CORRECTION, question 160: the layout, see own_list_loop_continue_skips_free.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void cont_for(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && k == 0)
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n)) CERASTES_INVARIANT(0 <= k && k <= 1000) for (; n != NULL && k < 1000; k++) {  // <- here
    struct node *next = n->next;
    if (n->value == 0) {
      n = next;
      continue;
    }
    free(n);
    n = next;
  }
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
