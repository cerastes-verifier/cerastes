#include <cerastes.h>
#include <stddef.h>
typedef int K(int x);
struct h { K *cb; };
CERASTES_PREDICATE bool a1(struct h *p) { return cerastes_owns_block(p) && !p->cb; }
CERASTES_PREDICATE bool a2(struct h *p) { return cerastes_owns_block(p) && !(p->cb != nullptr); }
CERASTES_PREDICATE bool a3(struct h *p) { return cerastes_owns_block(p) && (*p).cb == nullptr; }
CERASTES_PREDICATE bool a4(struct h *p) { return cerastes_owns_block(p) && p->cb == (K *)0; }
CERASTES_PREDICATE bool a5(struct h *p) { return cerastes_owns_block(p) && p->cb == nullptr; }
CERASTES_PREDICATE bool a6(struct h *p) { return cerastes_owns_block(p) && p->cb; }
