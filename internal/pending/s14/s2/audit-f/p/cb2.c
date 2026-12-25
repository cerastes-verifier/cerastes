#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
struct node;
CERASTES_PREDICATE bool nodes(struct node *n);
typedef void visit_fn(struct node *p)
    CERASTES_REQUIRES(nodes(p))
    CERASTES_ENSURES(nodes(p));
struct node { struct node *next; visit_fn *cb; };
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && n->cb != NULL);
}
void run(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head))
{
  struct node *n = head;
  int k = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= k)
  CERASTES_DECREASES(1000 - k)
  CERASTES_KEEPS()
  while (n != NULL && k < 1000) {
    CERASTES_UNFOLD(nodes(n));
    n->cb(n->next);
    n = n->next;
    k++;
  }
}
