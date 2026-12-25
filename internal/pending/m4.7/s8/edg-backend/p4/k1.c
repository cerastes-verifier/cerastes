#include "head.h"
typedef int Kz(int x) CERASTES_ENSURES(r, r >= 0);
CERASTES_PURE K *a1(struct holder *h) CERASTES_REQUIRES(armed(h) && h->cb != NULL) { return cerastes_unfolding(armed(h), h->cb); }
static void u1(struct holder *h) CERASTES_REQUIRES(armed(h) && a1(h) != NULL) CERASTES_ENSURES(armed(h)) {}
CERASTES_PURE int a2(struct holder *h) CERASTES_REQUIRES(armed(h) && h->cb == zero) { return cerastes_unfolding(armed(h), h->k); }
static void u2(struct holder *h) CERASTES_REQUIRES(armed(h) && a2(h) == 0) CERASTES_ENSURES(armed(h)) {}
CERASTES_PURE int a3(struct holder *h) CERASTES_REQUIRES(armed(h)) CERASTES_ENSURES(r, h->cb != NULL) { return cerastes_unfolding(armed(h), h->k); }
static void u3(struct holder *h) CERASTES_REQUIRES(armed(h) && a3(h) == 0) CERASTES_ENSURES(armed(h)) {}
CERASTES_PURE K *a4(struct holder *h) CERASTES_REQUIRES(armed(h));
CERASTES_PURE Kz *a4(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->cb); }
static void u4(struct holder *h) CERASTES_REQUIRES(armed(h) && a4(h) != NULL) CERASTES_ENSURES(armed(h)) {}
CERASTES_PURE K *a5(struct holder *h) { return h->cb; }
static void u5(struct holder *h) CERASTES_REQUIRES(armed(h) && a5(h) != NULL) CERASTES_ENSURES(armed(h)) {}
CERASTES_PURE K *a6(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), a6(h)); }
static void u6(struct holder *h) CERASTES_REQUIRES(armed(h) && a6(h) != NULL) CERASTES_ENSURES(armed(h)) {}
