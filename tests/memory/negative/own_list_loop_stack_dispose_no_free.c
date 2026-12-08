// expect: error leak @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 11: `stack_dispose`'s loop beside the site over `s` but no `free(s)` after it: the site stays in the frame (nothing of it is carried), its block is still held at the end: `leak` at the closing brace
// Pre-registered from record 0071 items 11 and 12, before any run; one error: `leak` at the closing brace (the header's block; the list is gone and its null instance is exempt)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose_keep(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}  // <- here
