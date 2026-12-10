#include "cand_b.h"
#include <stddef.h>
struct node { struct node *next; int value; };
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_DECREASES(nodes(n))
{ return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next)); }
CERASTES_PREDICATE bool nodes(struct node *n) { return n == NULL || (cerastes_owns_block(n) && nodes(n->next)); }

// a lemma whose body is annotations only: natively its parameters are unused
CERASTES_LEMMA void count_nonneg(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && nodes_count(n) >= 0)
{
  CERASTES_UNFOLD(nodes(n));
  CERASTES_FOLD(nodes(n));
}
