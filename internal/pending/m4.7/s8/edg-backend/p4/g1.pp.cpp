#include "headpp.h"
static void u1(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  CERASTES_GHOST(int g = get(h) == zero);
}
CERASTES_LEMMA(void lem(struct holder *h)
    CERASTES_REQUIRES(armed(h) && get(h) == zero)
    CERASTES_ENSURES(armed(h))
{
})
CERASTES_PURE int p1(struct holder *h) CERASTES_REQUIRES(armed(h) && get(h) == zero) { return cerastes_unfolding(armed(h), h->k); }
static int decl_only(struct holder *h) CERASTES_REQUIRES(armed(h) && get(h) == zero) CERASTES_ENSURES(armed(h));
static void u2(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  CERASTES_CHECK(get(h) != nullptr);
  CERASTES_CHECK(nullptr != get(h));
  CERASTES_CHECK(get(h) == h->cb);
}
