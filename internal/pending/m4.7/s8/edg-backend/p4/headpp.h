#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int K(int x) CERASTES_ENSURES(r, r >= 0);
typedef int K2(int x) CERASTES_ENSURES(r, r >= 1);

struct holder {
  K *cb;
  int k;
};

static int zero(int x) CERASTES_ENSURES(r, r == 0) { (void)x; return 0; }
static int one(int x) CERASTES_ENSURES(r, r == 1) { (void)x; return 1; }

CERASTES_PREDICATE bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != nullptr;
}

CERASTES_PREDICATE bool any(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE K *get(struct holder *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, r != nullptr)
{
  return cerastes_unfolding(armed(h), h->cb);
}
