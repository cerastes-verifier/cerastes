// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 7: a walk under an `if` and a `return` behind it that passes the give-back's place: the list is given back before the `return`
// Written from Audit F's program p/j6.c (S14 session 2), which ran on the frozen snapshot f1 before this file's first run; an outcome is a prediction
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

int nodes_count_if(struct node *head, int sel)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  struct node *n = head;
  int i = 0;
  if (sel > 0) {
    CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(head)))
    CERASTES_DECREASES(nodes_count(n))
    CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))
    while (n != NULL) {
      CERASTES_UNFOLD(nodes(n));
      n = n->next;
      i++;
    }
    if (sel > 5) {
      return -1;
    }
  }
  return (n == NULL) ? i : 0;
}
