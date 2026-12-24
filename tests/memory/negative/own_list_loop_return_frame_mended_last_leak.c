// expect: error leak @ L34
// mode: c23, c++20
// twin: tests/memory/own_list_loop_return_frame_mended.c
// Pins: the mend with a `break` that leaves the last node of the list undisposed: `leak` at the closing brace (the only twin of the mended test leaves with flip F2)
// Pre-registered from record 0038 "Amended by S12" item 7a (plan S12, flips F1 to F3, answer 1102), before the lowering changes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_clear_early(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = s->head;
  s->head = NULL;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    if (next == NULL) {
      break;
    }
    free(n);
    n = next;
  }
  return 0;
}  // <- here
