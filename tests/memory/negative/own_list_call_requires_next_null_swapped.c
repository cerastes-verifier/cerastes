// expect: error precondition @ L41
// mode: c23, c++20
// twin: tests/memory/own_list_call_stack_and_node.c
// Pins: 0071 item 4 (a pure clause beside a block site at a call; the null fold's outcome does not depend on the order of the sites): `both(s, n)` requires `n->next == NULL` but the caller's node links to a second block: the single `precondition` at the call (the callee's clauses swapped (the block site of `n` first))
// Pre-registered from the null fold's change (il-analyst report 9; probes build/m4.5f4/s1/fa/diag/A.c, As.c, B.c), before any run on the rebuilt binary; one error: `precondition` at the call (probe As.c); the first draft, which stored the node in the stack's head, was the SF1 shape and is not this one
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
    CERASTES_REQUIRES(cerastes_owns_block(n) && cerastes_owns_block(s) && n->next == NULL)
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
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = NULL;
  m->value = 1;
  n->next = m;
  n->value = 0;
  both(s, n);  // <- here
}
