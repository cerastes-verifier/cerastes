// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4, 8, 10 and 11 (the control of the alias pair): a node `m` held as a `requires` site (its block and the list instance over `m->next`), the loop's holder `n` is loaded from `m->next` (the unit's list, the way `stack_dispose` loads `s->head`), the loop disposes that list, the header node `m` stays in the frame and the `ensures` hands it back with `m->next == NULL` (stored before the loop)
// Pre-registered from record 0071 items 4, 8, 10 and 11, before any run; verifies in both modes once Part C lands (UNSURE: the 'take' shape as in own_list_loop_return_frame_mended.c; a node's site beside a list loop is the same row as a stack's)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_clear_rest(struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(m))
    CERASTES_ENSURES(cerastes_owns_block(m) && m->next == NULL)
{
  struct node *n = m->next;
  m->next = NULL;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
