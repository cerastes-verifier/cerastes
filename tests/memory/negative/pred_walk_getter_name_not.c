// expect: error invariant-preserved @ L52
// mode: c23, c++20
// twin: tests/memory/pred_walk_getter_name.c
// Pins: 0077 items 5 and 12: a condition over the callback getter that does not hold for the list one node back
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

CERASTES_PURE fn_t *nodes_head_cb(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? NULL : n->cb);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->cb == inc && nodes_count(n->next) < INT_MAX);
}

int nodes_run(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(head)))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i && (nodes_head_cb(n) != inc || nodes_count(n) == 0), cerastes_whole(nodes_count(n)) == i + nodes_count(n))  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    x = n->cb(x);
    n = n->next;
    i++;
  }
  (void)i;
  return x;
}
