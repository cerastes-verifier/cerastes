// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 items 6 and 9: a walk inside a walk of the same list, the inner clause carrying the count: the outer integer measure survives the inner give-back (1410's limit is the instance measure's)
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction; first-run correction (question 160): written after a probe's run, which showed that the walk inside the walk verifies where the inner clause carries the count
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
  CERASTES_KEEPS(nodes_count(m) <= INT_MAX - o, true)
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
    }
    (void)i;
    CERASTES_UNFOLD(nodes(m));
    m = m->next;
    o++;
  }
  (void)o;
}
