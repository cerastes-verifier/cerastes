#include "headpp.h"
CERASTES_PURE K *nog(struct holder *h)
    CERASTES_REQUIRES(any(h))
{
  return cerastes_unfolding(any(h), h->cb);
}
static void use(struct holder *h)
    CERASTES_REQUIRES(any(h))
    CERASTES_ENSURES(any(h) && nog(h) != nullptr)
{
}
