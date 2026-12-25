#include <cerastes.h>
#include <stddef.h>
struct holder { int a; int k; };
CERASTES_PREDICATE bool holder(struct holder *h) { return cerastes_owns_block(h); }
CERASTES_PURE int gk(struct holder *h) CERASTES_REQUIRES(holder(h)) { return cerastes_unfolding(holder(h), h->k); }
int use(struct holder *h) CERASTES_REQUIRES(holder(h)) CERASTES_ENSURES(r, holder(h)) { CERASTES_CHECK(gk(h) ?: 1); return 0; }
