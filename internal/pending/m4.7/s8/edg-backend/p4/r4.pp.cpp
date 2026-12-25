#include "headpp.h"
struct other { K2 *cb; };
CERASTES_PREDICATE bool armed2(struct other *h) { return cerastes_owns_block(h) && h->cb != nullptr; }
CERASTES_PURE K2 *get2(struct other *h) CERASTES_REQUIRES(armed2(h)) { return cerastes_unfolding(armed2(h), h->cb); }
static void u1(struct holder *a, struct other *b)
    CERASTES_REQUIRES(armed(a) && armed2(b) && get(a) == get2(b))
    CERASTES_ENSURES(armed(a) && armed2(b)) {}
CERASTES_PURE K2 *get3(struct holder *h) CERASTES_REQUIRES(armed(h)) { return cerastes_unfolding(armed(h), h->cb); }
static void u3(struct holder *a) CERASTES_REQUIRES(armed(a) && get3(a) != nullptr) CERASTES_ENSURES(armed(a)) {}
