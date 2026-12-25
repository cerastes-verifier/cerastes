#include <cerastes.h>
#include <stddef.h>

typedef int fn_t(int);
struct holder {
  fn_t *cb;
};
static int f(int x) { return x; }
static int g(int x) { return x; }
static void steal(void) {}
static int counter(int x) { return x; }

CERASTES_PREDICATE bool u_ok1(struct holder *p) { return cerastes_owns_block(p) && p->cb == f; }
CERASTES_PREDICATE bool u_ok2(struct holder *p) { return cerastes_owns_block(p) && &f != p->cb; }
CERASTES_PREDICATE bool u1(struct holder *p) { return cerastes_owns_block(p) && p->cb == (fn_t *)g; }
CERASTES_PREDICATE bool u2(struct holder *p) { struct holder *q = p; return cerastes_owns_block(p) && q->cb == f; }
CERASTES_PREDICATE bool u3(struct holder *p) { return cerastes_owns_block(p) && (p->cb = f) == f; }
CERASTES_PREDICATE bool u4(struct holder *p) { return cerastes_owns_block(p) && p->cb == f && f(1); }
CERASTES_PREDICATE bool u5(struct holder *p) { return cerastes_owns_block(p) && p->cb == (steal(), f); }
CERASTES_PREDICATE bool u6(struct holder *p) { return cerastes_owns_block(p) && p->cb == counter && counter != NULL; }

int main(void) { return 0; }
