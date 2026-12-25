#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int step_fn(int x)
    CERASTES_REQUIRES(x >= 0 && x < INT_MAX)
    CERASTES_ENSURES(r, r > x);
struct node { struct node *next; step_fn *cb; };
int inc(int x)
    CERASTES_REQUIRES(x >= 0 && x < INT_MAX)
    CERASTES_ENSURES(r, r > x)
{
  return x + 1;
}
int bad(int x)
{
  return x;
}
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}
CERASTES_PURE step_fn *nodes_head_cb(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? NULL : n->cb);
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->cb != NULL && nodes_count(n->next) < INT_MAX);
}
int run(struct node *head, int x, step_fn *fp)
    CERASTES_REQUIRES(nodes(head) && 0 <= x && x < 100)
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  struct node *n = head;
  int i = 0;
  
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n) && i + nodes_count(n) == cerastes_old_value(nodes_count(head)) && 0 <= x && x < 100)
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i && (nodes_head_cb(n) != NULL || nodes_count(n) == 0), cerastes_whole(nodes_count(n)) == i + nodes_count(n) && (nodes_head_cb(n) != NULL || nodes_count(n) == 0))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    int y = n->cb(x); if (y < 100) { x = y; }
    n = n->next;
    i++;
  }
  (void)i;
  return x;
}
