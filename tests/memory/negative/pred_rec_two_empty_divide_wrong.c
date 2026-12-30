// expect: error division-by-zero @ L25
// mode: c23, c++20
// twin: tests/memory/pred_rec_two_empty_divide.c
// Pins: the guard `p != NULL` under which an instance of `nodes(p)` in a contract holds what stands for the list's lifetime: without it two empty lists hold one permission twice, the method's precondition is false, and nothing in its body is reported
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the division
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int both_empty(struct node *a, struct node *b)
    CERASTES_REQUIRES(nodes(a) && nodes(b))
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  int d = a == NULL && b == NULL ? 0 : 1;
  // the list may be empty twice
  return 1 / d;  // <- here
}
