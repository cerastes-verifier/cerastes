#include <cerastes.h>
#include <stddef.h>

typedef int K(int x);
struct h { K *cb; int k; };
static int inc(int x) { return x; }

CERASTES_PREDICATE bool P(struct h *p) { return cerastes_owns_block(p) && p->cb != nullptr; }
CERASTES_PREDICATE bool PN(struct h *p) { return p == nullptr || (cerastes_owns_block(p) && p->cb != nullptr); }

CERASTES_PURE K *g1(struct h *p) CERASTES_REQUIRES(P(p)) { return cerastes_unfolding(P(p), p->cb); }
CERASTES_PURE K *g2(struct h *p) CERASTES_REQUIRES(PN(p)) { return cerastes_unfolding(PN(p), p == nullptr ? nullptr : p->cb); }
CERASTES_PURE int g3(struct h *p) CERASTES_REQUIRES(P(p)) { return cerastes_unfolding(P(p), p->cb == inc ? 1 : 0); }
CERASTES_PURE bool g4(struct h *p) CERASTES_REQUIRES(P(p)) { return cerastes_unfolding(P(p), p->cb != nullptr); }
CERASTES_PURE bool g5(struct h *p) CERASTES_REQUIRES(P(p)) { return cerastes_unfolding(P(p), p->cb == inc); }
CERASTES_PURE int g6(struct h *p) CERASTES_REQUIRES(P(p)) { return cerastes_unfolding(P(p), p->k + (&inc != p->cb)); }
CERASTES_PURE K *g7(struct h *p) CERASTES_REQUIRES(P(p)) CERASTES_ENSURES(r, r != nullptr) { return cerastes_unfolding(P(p), p->k > 0 ? p->cb : nullptr); }
void use(struct h *p) CERASTES_REQUIRES(P(p)) CERASTES_ENSURES(P(p) && g1(p) == inc && g1(p) != nullptr && g1(p) == cerastes_old_value(g1(p)));
