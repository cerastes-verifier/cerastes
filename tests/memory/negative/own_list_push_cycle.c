// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 items 7 and 8: `n->next = n` passes the value rule by its first disjunct (the function holds `n`'s token) but the fold of `n` needs the list `n->next` owns, which is `n` itself and not held
// Pre-registered from record 0071 items 7 and 8, before any run; one error: `permission` at the closing brace ("… without holding the list `n->next` owns: cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond"); the cycle is caught at the hand-over, not at the store
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = n;
  n->value = value;
  s->head = n;
}  // <- here
