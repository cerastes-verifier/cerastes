#include "headpp.h"
CERASTES_PURE int pure_of(struct holder *h) CERASTES_REQUIRES(armed(h) && get(h) != nullptr) { return cerastes_unfolding(armed(h), h->k); }
static void u1(struct holder *h) CERASTES_REQUIRES(armed(h) && get(h)) CERASTES_ENSURES(armed(h)) {}
static void u2(struct holder *h) CERASTES_REQUIRES(armed(h) && !get(h)) CERASTES_ENSURES(armed(h)) {}
static void u3(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  ;
}
static void u4(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  CERASTES_GHOST(K *g = get(h));
}
static void u5(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  CERASTES_GHOST(bool g = get(h) == zero);
}
static void u6(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  CERASTES_UNFOLD(armed(h));
  int x = h->cb(1);
  CERASTES_FOLD(armed(h));
  CERASTES_CHECK(get(h)(1) >= 0);
  (void)x;
}
static void u7(struct holder *h) CERASTES_REQUIRES(armed(h) && cerastes_unfolding(armed(h), h->cb) == zero) CERASTES_ENSURES(armed(h)) {}
static void u8(struct holder *h) CERASTES_REQUIRES(armed(h) && cerastes_unfolding(armed(h), h->cb != nullptr)) CERASTES_ENSURES(armed(h)) {}
static void u9(struct holder *h, int n) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(armed(h))
{
  int i = 0;
  CERASTES_INVARIANT(armed(h) && 0 <= i)
  CERASTES_DECREASES(get(h))
  while (i < n) { i += 1; }
}
