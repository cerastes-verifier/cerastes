#include <cerastes.h>
#include <stddef.h>

typedef int fn_t(int);
struct holder {
  fn_t *cb;
};
static int st(int x) { return x; }

CERASTES_PREDICATE bool a1(struct holder *h) { return cerastes_owns_block(h) && h->cb == (fn_t *)st; }
CERASTES_PREDICATE bool a3(struct holder *h) { return cerastes_owns_block(h) && h->cb == (0, st); }
CERASTES_PREDICATE bool a4(struct holder *h) { return cerastes_owns_block(h) && h->cb == _Generic(0, int: st, default: st); }
CERASTES_PREDICATE bool a5(struct holder *h) { return cerastes_owns_block(h) && h->cb == &*st; }

void use(struct holder *h)
    CERASTES_REQUIRES(a1(h) && a3(h) && a4(h) && a5(h))
{
}
