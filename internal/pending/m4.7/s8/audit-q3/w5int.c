#include <cerastes.h>
#include <stddef.h>
struct holder { int a; int k; struct holder *n; };
CERASTES_PREDICATE bool slot(struct holder *h) { return h == NULL || (cerastes_owns_block(h) && slot(h->n)); }
CERASTES_PURE int g2(struct holder *h) CERASTES_REQUIRES(slot(h) && h != NULL) { return cerastes_unfolding(slot(h), h->k); }
int f(struct holder *h) CERASTES_REQUIRES(slot(h)) CERASTES_ENSURES(r, slot(h) && (h == NULL || g2(h) == g2(h) + 0)) { return 0; }
