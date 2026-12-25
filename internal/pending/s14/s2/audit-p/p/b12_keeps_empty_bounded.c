#include <cerastes.h>
#include <limits.h>
#include <stdbool.h>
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
void list_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
}
void list_zero(struct node *list)
    CERASTES_REQUIRES(nodes(list))
    CERASTES_ENSURES(nodes(list))
{
  struct node *n = list;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS()
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n->value = 0;
    n = n->next;
  }
}
