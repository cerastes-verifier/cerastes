#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int K1(int x) CERASTES_ENSURES(r, r >= 0);
typedef int fn_t(int);
struct holder { K1 *cb; int k; };
CERASTES_PREDICATE bool holder(struct holder *h)
{ return cerastes_owns_block(h) && h->cb != NULL; }
CERASTES_PREDICATE bool slot(struct holder *h) { return h == NULL || (cerastes_owns_block(h) && h->cb != NULL); }
CERASTES_PURE int g2(struct holder *h) CERASTES_REQUIRES(slot(h) && h == NULL) { return cerastes_unfolding(slot(h), h == NULL ? 0 : h->k); }
