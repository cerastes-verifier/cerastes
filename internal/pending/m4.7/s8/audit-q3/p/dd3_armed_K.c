#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
typedef int K1(int x) CERASTES_ENSURES(r, r >= 0);
struct holder { K1 *cb; int k; };
static int good(int x) CERASTES_ENSURES(r, r >= 0) { (void)x; return 1; }
CERASTES_PREDICATE bool ar(struct holder *h) { return cerastes_owns_block(h) && h->cb != NULL; }
CERASTES_PURE int g(struct holder *h) CERASTES_REQUIRES(ar(h)) { return cerastes_unfolding(ar(h), h->cb == NULL ? h->k : 1); }
