#include "headpp.h"
CERASTES_PURE K *m1(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), zero); }
CERASTES_PURE K *m2(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), get(h)); }
CERASTES_PURE K *m3(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->k > 0 ? h->cb : zero); }
CERASTES_PURE int m4(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->cb ? 1 : 0); }
CERASTES_PURE int m5(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), !h->cb); }
CERASTES_PURE int m6(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->cb == h->cb); }
CERASTES_PURE int m7(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), (*h).cb == zero); }
CERASTES_PURE int m8(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), zero == one); }
CERASTES_PURE int m9(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->cb == (K *)zero); }
CERASTES_PURE K *m10(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(r, r == zero) { return cerastes_unfolding(armed(h), h->cb); }
CERASTES_PURE K *m11(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(r, r != nullptr) CERASTES_ENSURES(r, r != nullptr) { return cerastes_unfolding(armed(h), h->cb); }
CERASTES_PURE K *m12(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(r, !r) { return cerastes_unfolding(armed(h), h->cb); }
CERASTES_PURE int m13(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(r, r == 0) { return cerastes_unfolding(armed(h), 0); }
static void use(struct holder *h)
    CERASTES_REQUIRES(armed(h) && m1(h) == zero && m2(h) == zero && m3(h) == zero && m4(h) == 1 && m5(h) == 1 && m6(h) == 1 && m7(h) == 1 && m8(h) == 1 && m9(h) == 1 && m10(h) == zero && m11(h) == zero && m12(h) == zero && m13(h) == 0)
    CERASTES_ENSURES(armed(h))
{
}
