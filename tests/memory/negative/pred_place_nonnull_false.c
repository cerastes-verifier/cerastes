// expect: error check @ L70
// mode: c23, c++20
// twin: tests/memory/pred_place_nonnull.c
// Pins: vacuity: the state with a non-nullable instance over the place is feasible
// From Audit N's probe d22 (auditor-report-6.md), written after Part N1's code (test-mutator-e); not pre-registered
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct holder {
  struct node *head;
  int tag;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

struct box {
  int v;
};

struct owner {
  struct box *b;
};

CERASTES_PREDICATE bool boxed(struct box *b)
{
  return cerastes_owns_block(b);
}

void bump(struct box **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && boxed(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && boxed(*n))
{
  struct box *b = *n;
  CERASTES_UNFOLD(boxed(b));
  if (b->v < 100) {
    b->v = b->v + 1;
  }
  CERASTES_FOLD(boxed(b));
  CERASTES_CHECK(1 == 0);  // @here
}

int main(void)
{
  struct owner *o = (struct owner *)malloc(sizeof(struct owner));
  if (o == NULL) {
    abort();
  }
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  b->v = 1;
  CERASTES_FOLD(boxed(b));
  o->b = b;
  bump(&o->b);
  struct box *c = o->b;
  CERASTES_UNFOLD(boxed(c));
  free(c);
  free(o);
  return 0;
}
