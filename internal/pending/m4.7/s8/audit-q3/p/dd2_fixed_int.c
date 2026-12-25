#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
typedef int K1(int x) CERASTES_ENSURES(r, r >= 0);
struct holder { K1 *cb; int k; };
static int good(int x) CERASTES_ENSURES(r, r >= 0) { (void)x; return 1; }
CERASTES_PREDICATE bool fx(struct holder *h) { return cerastes_owns_block(h) && h->cb == good; }
CERASTES_PURE int g(struct holder *h) CERASTES_REQUIRES(fx(h)) CERASTES_ENSURES(r, r == 1) { return cerastes_unfolding(fx(h), h->cb == good ? 1 : h->k); }
