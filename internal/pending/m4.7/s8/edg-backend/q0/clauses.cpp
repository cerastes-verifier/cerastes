#include <cerastes.h>
#include <stddef.h>

typedef int K(int x) CERASTES_REQUIRES(x > 0);
typedef int K2(int);
struct h { int (*cb)(int); K *k; };

static int st(int x) { return x; }
int decl(int x);
static int later(int x);

CERASTES_PREDICATE bool a1(struct h *p) { return cerastes_owns_block(p) && p->cb == nullptr; }
CERASTES_PREDICATE bool a2(struct h *p) { return cerastes_owns_block(p) && nullptr == p->cb; }
CERASTES_PREDICATE bool a3(struct h *p) { return cerastes_owns_block(p) && p->cb == 0; }
CERASTES_PREDICATE bool a4(struct h *p) { return cerastes_owns_block(p) && p->cb == st; }
CERASTES_PREDICATE bool a5(struct h *p) { return cerastes_owns_block(p) && st == p->cb; }
CERASTES_PREDICATE bool a6(struct h *p) { return cerastes_owns_block(p) && p->cb == &st; }
CERASTES_PREDICATE bool a7(struct h *p) { return cerastes_owns_block(p) && p->cb != st; }
CERASTES_PREDICATE bool a8(struct h *p) { return cerastes_owns_block(p) && p->cb == decl; }
CERASTES_PREDICATE bool a9(struct h *p) { return cerastes_owns_block(p) && p->cb == later; }
CERASTES_PREDICATE bool a10(struct h *p) { return cerastes_owns_block(p) && p->k == st; }
CERASTES_PREDICATE bool a11(struct h *p) { return cerastes_owns_block(p) && p->k == (K *)st; }
CERASTES_PREDICATE bool a12(struct h *p) { return cerastes_owns_block(p) && &st == p->cb; }

static int later(int x) { return x; }
