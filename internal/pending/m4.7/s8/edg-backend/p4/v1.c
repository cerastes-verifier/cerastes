#include "head.h"
static int neg(int x) { (void)x; return -1; }
struct inner { K *cb; };
struct outer { struct inner *next; };
CERASTES_PREDICATE bool armed4(struct inner *h) { return cerastes_owns_block(h) && h->cb != NULL; }
CERASTES_PURE int is_neg_k(struct inner *h) CERASTES_REQUIRES(armed4(h)) { return cerastes_unfolding(armed4(h), h->cb == neg ? 1 : 0); }
CERASTES_PREDICATE bool wrap(struct outer *o)
{
  return cerastes_owns_block(o) && armed4(o->next) && is_neg_k(o->next) == 0;
}
void use(struct outer *o) CERASTES_REQUIRES(wrap(o)) CERASTES_ENSURES(wrap(o)) {}
