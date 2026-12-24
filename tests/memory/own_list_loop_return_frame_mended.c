// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 11 and Q-C5's mend: `stack_clear_early` takes the list out of the header (`n = s->head; s->head = NULL`), disposes it with a list loop beside the site over `s` and returns AFTER the loop, where the site is in the frame and the `ensures` hands it back (the header holds the null instance, folded at the `return`); own_list_loop_return_frame.c is the same function returning from inside the loop (reported until S12)
// Pre-registered from record 0071 items 8, 11 and 12 (the loop leaves the site in the frame; the return meets the function's end rows), before any run; verifies in both modes once Part C lands (UNSURE: the 'take' shape `n = s->head; s->head = NULL` before the loop: no existing own_list_* test stores NULL into the header while a local holds the list; if it does not verify, the first run decides the shape and the limit twin follows)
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
    free(n);
    n = next;
  }
  return 0;
}
