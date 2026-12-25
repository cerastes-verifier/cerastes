// expect: error invariant-preserved @ L55
// mode: c23, c++20
// twin: tests/memory/pred_walk_callback.c
// Pins: 0077 items 5 and 12 and 0076 item 24: the clause says the whole's callbacks are the rest's, forgetting the nodes passed
// Pre-registered from record 0077 (S14 session 2), before this test's first run; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct node {
  struct node *next;
  fn_t *cb;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PURE int nodes_all_inc(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 1)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 1 : (n->cb == inc ? nodes_all_inc(n->next) : 0));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->cb != NULL && nodes_count(n->next) < INT_MAX);
}

int nodes_apply(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head))
{
  struct node *n = head;
  int i = 0;
  int sofar = 1;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && (sofar != 0 ? nodes_all_inc(n) : 0) == cerastes_old_value(nodes_all_inc(head)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_all_inc(n)) == nodes_all_inc(n))  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    if (n->cb != inc) {
      sofar = 0;
    }
    x = n->cb(x);
    n = n->next;
    i++;
  }
  (void)i;
  return sofar != 0 ? x : 0;
}
