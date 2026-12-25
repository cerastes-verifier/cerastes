#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
typedef int K1(int x) CERASTES_ENSURES(r, r >= 0);
struct holder { K1 *cb; int k; };
static int good(int x) CERASTES_ENSURES(r, r >= 0) { (void)x; return 1; }
CERASTES_PREDICATE bool idle(struct holder *h) { return cerastes_owns_block(h) && h->cb == NULL; }
CERASTES_PURE int g(struct holder *h) CERASTES_REQUIRES(idle(h)) CERASTES_ENSURES(r, r == 0) { return cerastes_unfolding(idle(h), h->cb == NULL ? 0 : h->k); }
