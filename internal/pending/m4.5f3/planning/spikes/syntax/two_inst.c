#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *list_reverse(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *m = NULL;
  CERASTES_FOLD(nodes(m));
  CERASTES_INVARIANT(nodes(n) && nodes(m))
  CERASTES_DECREASES(nodes(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    n->next = m;
    m = n;
    n = next;
    CERASTES_FOLD(nodes(m));
  }
  CERASTES_UNFOLD(nodes(n));
  return m;
}
