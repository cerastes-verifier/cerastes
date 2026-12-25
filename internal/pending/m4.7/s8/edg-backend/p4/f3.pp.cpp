#include "headpp.h"
CERASTES_PURE K *bad(struct holder *h)
    CERASTES_REQUIRES(any(h))
    CERASTES_ENSURES(r, r != nullptr)
{
  return cerastes_unfolding(any(h), h->cb);
}
static void use(struct holder *h)
    CERASTES_REQUIRES(any(h))
    CERASTES_ENSURES(any(h) && bad(h) != nullptr)
{
}
