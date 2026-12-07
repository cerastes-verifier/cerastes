// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/pred_two_chunks_unfold.c
// Pins: 0071 item 13 (audit T's N5): the same function without the contract's `p == a || p == b`: `p` is a pointer the function knows nothing about, so the `unfold` is the user's `permission` error ("unfolds `nodes(p)`, which this function does not hold"); on the paths where `p` aliases `a` or `b` the `fold` gives the instance back, so nothing else stands
// Pre-registered from record 0071 item 13 and audit T's N5, before any run; one error: `permission` at the `unfold`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void open_unheld(struct node *a, struct node *b, struct node *p)
    CERASTES_REQUIRES(nodes(a) && nodes(b) && a != b)
    CERASTES_ENSURES(nodes(a) && nodes(b))
{
  (void)a;
  (void)b;
  CERASTES_UNFOLD(nodes(p));  // <- here
  CERASTES_FOLD(nodes(p));
}
