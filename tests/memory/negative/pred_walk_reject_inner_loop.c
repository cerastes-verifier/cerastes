// expect: rejected cerastes-unsupported_annotation @ L38
// mode: c23, c++20
// twin: tests/memory/pred_walk_count.c
// Pins: 0077 item 1: the clause on a walk that holds a loop with an instance that is no kept walk
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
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

int nodes_walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, true)  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *m = n->next;
    CERASTES_INVARIANT(nodes(m))
    CERASTES_DECREASES(nodes_count(m))
    while (m != NULL) {
      CERASTES_UNFOLD(nodes(m));
      m = m->next;
    }
    n = n->next;
    i++;
  }
  return i;
}
