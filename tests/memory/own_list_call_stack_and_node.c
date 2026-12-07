// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4 and 8 (the null fold on demand serves each hand-over by itself): `both(s, n)` over a non-empty stack and a node whose `next` is NULL: the stack's list is held, the node's null instance is made at the call; verifies
// Pre-registered from the null fold's change (il-analyst report 9; probes build/m4.5f4/s1/fa/diag/A.c, As.c, B.c), before any run on the rebuilt binary; verifies in both modes Native-ok correction: `(void)s;` in `both` (the unused-parameter warning of the ordinary compilers); the verified verdict was the first run's.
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
  (void)s;
  free(n);
}

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  both(s, n);
}
