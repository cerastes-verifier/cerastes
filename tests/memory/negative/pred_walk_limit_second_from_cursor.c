// expect: error permission @ L50
// mode: c23, c++20
// twin: tests/memory/pred_walk_two.c
// Pins: 0077 'Not built' (listed limit): a second walk that starts from the first one's cursor through another variable, while the list is lent
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction; first-run correction (question 160): `permission` at the invariant, not `invariant-entry`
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

int nodes_twice_from_cursor(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, true)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->value == 0) {
      CERASTES_FOLD(nodes(n));
      break;
    }
    n = n->next;
    i++;
  }
  struct node *m = n;
  int j = 0;
  CERASTES_INVARIANT(nodes(m) && 0 <= j && j <= INT_MAX - nodes_count(m))  // <- here
  CERASTES_DECREASES(nodes_count(m))
  CERASTES_KEEPS(nodes_count(m) <= INT_MAX - j, true)
  while (m != NULL) {
    CERASTES_UNFOLD(nodes(m));
    m = m->next;
    j++;
  }
  return j;
}
