// expect: rejected cerastes-unsupported_annotation @ L50
// expect: rejected cerastes-unsupported_annotation @ L58
// mode: c23, c++20
// twin: tests/memory/pred_place_keep.c
// Pins: item 13, "the two lists name one place": an instance over another parameter's place in the `ensures`, also where `n == m`
// From Audit N's probe c39, e04 (auditor-report-6.md), written after Part N1's code (test-mutator-e); not pre-registered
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

void other(struct node **n, struct node **m)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*m) && nodes(*m))  // @a
{
  (void)n;
  (void)m;
}

void same(struct node **n, struct node **m)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && n == m)
    CERASTES_ENSURES(cerastes_owns(*m) && nodes(*m))  // @b
{
  (void)n;
  (void)m;
}
