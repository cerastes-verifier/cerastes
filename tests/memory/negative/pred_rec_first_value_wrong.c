// expect: error null-dereference @ L25
// mode: c23, c++20
// twin: tests/memory/pred_rec_first_value.c
// Pins: the guard `n != NULL` under which an unfolded predicate body gives the facts of its second disjunct: without it the body of `nodes(n)` says `n != NULL` of every `n`, and the read of the empty list's head is not reported
// Pre-registered (M4.8 session 2), before this file's first run: the one error at the read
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

int first(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_UNFOLD(nodes(n));
  int v;
  v = n->value;  // <- here
  CERASTES_FOLD(nodes(n));
  return v;
}
