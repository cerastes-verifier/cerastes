// expect: rejected cerastes-unsupported_statement @ L24
// mode: c23, c++20
// twin: tests/memory/own_walk_last.c
// Pins: 0077 item 10 with 'Not built': a chain that starts at a holder in a kept walk's condition stays refused (the loop reads the header)
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; today's outcome, run on the frozen base (2026-12-24)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_walk(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL && s->head->value == 0) {  // <- here
    n = n->next;
  }
}
