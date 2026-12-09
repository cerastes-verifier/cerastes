// expect: rejected cerastes-unsupported_statement @ L37
// mode: c23, c++20
// twin: tests/memory/own_list_loop_holder_per_iteration.c
// Pins: 0073 item 14 and 'Not built' (home M8): the same for a parameter of the function (a holder the function holds by its `requires` site, handed over inside a loop that neither holds nor declares it)
// Pre-registered from record 0073 item 14 and 'Not built', before any run; one rejection (UNSURE: as own_list_reject_loop_handover_outer_variable.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
  free(s);
}

void g(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {  // <- here
    stack_dispose(s);
    i++;
  }
}
