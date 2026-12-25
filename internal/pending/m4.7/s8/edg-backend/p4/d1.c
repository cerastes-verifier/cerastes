#include "head.h"
int ext_bad(int x) CERASTES_ENSURES(r, r == -1);
int ext_none(int x);
CERASTES_PREDICATE bool is_bad(struct holder *h) { return cerastes_owns_block(h) && h->cb == ext_bad; }
CERASTES_PREDICATE bool is_none(struct holder *h) { return cerastes_owns_block(h) && h->cb != ext_none; }
static void u(struct holder *h) CERASTES_REQUIRES(is_bad(h) && is_none(h)) CERASTES_ENSURES(is_bad(h) && is_none(h)) {}
