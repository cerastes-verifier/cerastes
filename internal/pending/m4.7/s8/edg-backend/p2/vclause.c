#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int K(int x) CERASTES_ENSURES(r, r >= 0);
struct inner { K *cb; int k; };
struct outer { struct inner *next; };

static int neg(int x) { (void)x; return -1; }

CERASTES_PREDICATE bool is_neg(struct inner *h) { return cerastes_owns_block(h) && h->cb == neg; }

CERASTES_PURE int inner_k(struct inner *h)
    CERASTES_REQUIRES(is_neg(h))
{
  return cerastes_unfolding(is_neg(h), h->k);
}

CERASTES_PREDICATE bool wrap(struct outer *o)
{
  return cerastes_owns_block(o) && is_neg(o->next) && inner_k(o->next) == 0;
}

void use(struct outer *o)
    CERASTES_REQUIRES(wrap(o))
    CERASTES_ENSURES(wrap(o))
{
}
