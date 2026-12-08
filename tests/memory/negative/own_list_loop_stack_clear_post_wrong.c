// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/own_list_loop_stack_clear.c
// Pins: 0071 item 12: the same function claims `s->head != NULL` after the clear: one `postcondition` at the `return`
// Pre-registered from record 0071 item 12, before any run; one error: `postcondition` at the `return`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int stack_clear(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  s->head = NULL;
  return 0;  // <- here
}
