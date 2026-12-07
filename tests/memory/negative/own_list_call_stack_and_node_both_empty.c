// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/own_list_call_stack_and_node.c
// Pins: 0071 item 4 and the listed limit (two empty lists at one call: the pair row, as for 0070): `both(s, n)` over an empty stack and a node whose `next` is NULL: two null instances of the list predicate, which the strict pair row cannot tell from one instance named twice; PINNED FALSE ALARM (a later row may accept it)
// Pre-registered from the null fold's change (il-analyst report 9; probes build/m4.5f4/s1/fa/diag/A.c, As.c, B.c), before any run on the rebuilt binary; one error: `permission` at the call (the pair row; probe B.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n) && n->next == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  free(n);
}

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  both(s, n);  // <- here
}
