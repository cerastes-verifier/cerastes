#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
struct node;
typedef void visit_fn(struct node *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(p == NULL || cerastes_owns_block(p));
struct node { CERASTES_OWNING struct node *next; visit_fn *cb; };
void run(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->cb != NULL) {
      n->cb(n->next);
    }
    n = n->next;
  }
}
