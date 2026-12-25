// expect: error leak @ L50
// mode: c23, c++20
// twin: tests/memory/pred_walk_nested_same.c
// Pins: 0077 item 6 (a limit, fail closed): a walk inside a walk of the same list whose two clauses have one shape: the enclosing back edge's row of the inner walk cannot tell the outer wand from its own (a correct program)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction; first-run correction (question 160): written after a probe's run, which found the `leak`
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

void nodes_pairs(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head))
{
  struct node *m = head;
  int o = 0;
  CERASTES_INVARIANT(nodes(m) && 0 <= o && o <= INT_MAX - nodes_count(m))
  CERASTES_DECREASES(nodes_count(m))
  CERASTES_KEEPS(nodes_count(m) <= INT_MAX - o, cerastes_whole(nodes_count(m)) == o + nodes_count(m))
  while (m != NULL) {
    struct node *n = m;
    int i = 0;
    CERASTES_GHOST(int c0 = nodes_count(m));
    CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == c0)
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
    while (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      n = n->next;
      i++;
    }  // <- here
    (void)i;
    CERASTES_UNFOLD(nodes(m));
    m = m->next;
    o++;
  }
  (void)o;
}
