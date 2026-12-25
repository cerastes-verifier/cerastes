// expect: error leak @ L36
// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/own_walk_saved_next.c
// Pins: 0077 items 1, 5 and 14 (question 1416): the same with a walk over a NULL local in front, which leaves a spare empty instance that a wand's script could fold from instead of the cursor's: still today's `leak`, and the `ensures` is unmet
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; the frozen base also reports a `leak` at the inner walk's brace (today's inner walk), which the kept walk removes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void cut(struct node **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  *pp = NULL;
}

void nodes_cut(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *x = n->next;
    struct node *e = NULL;
    CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
    while (e != NULL) {
      e = e->next;
    }
    cut(&n->next);
    n = x;
  }  // <- here
}  // <- here2
