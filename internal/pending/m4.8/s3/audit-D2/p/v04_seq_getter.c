#include <cerastes.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
CERASTES_PREDICATE bool nodes(struct node *n) { return n == NULL || (cerastes_owns_block(n) && nodes(n->next)); }
CERASTES_PURE cerastes_seq(int) vals(struct node *n) CERASTES_REQUIRES(nodes(n))
{ return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), vals(n->next))); }
CERASTES_PURE int len(struct node *n) CERASTES_REQUIRES(nodes(n))
{ return cerastes_unfolding(nodes(n), n == NULL ? 0 : (cerastes_seq_len(vals(n->next)) == 0 ? 1 : 2)); }
void f(struct node *n) CERASTES_REQUIRES(nodes(n) && len(n) >= 0) CERASTES_ENSURES(nodes(n)) { }
