// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/own_via_cond_fold_above.c
// Pins: LISTED LIMIT (0073 item 19, 'Not built'): a condition that reads memory is dropped, so where it is false the read's `unfold` may open `o` through the
// unset link; the written `CERASTES_FOLD` of `x`, whose link is `o`, then misses it: a correct program, `permission` at the fold
// Written after S18's first Part U build, from the orchestrator's probe
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int fold_above(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = have != 0;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  struct node *x = (struct node *)malloc(sizeof(struct node));
  if (x == NULL) {
    abort();
  }
  x->next = o;
  x->value = 1;
  int v = n->value != 0 && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(x));  // <- here
  CERASTES_UNFOLD(cerastes_owns_block(x));
  struct node *rest = x->next;
  free(x);
  CERASTES_INVARIANT(rest == NULL || cerastes_owns_block(rest))
  while (rest != NULL) {
    struct node *q = rest->next;
    free(rest);
    rest = q;
  }
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
