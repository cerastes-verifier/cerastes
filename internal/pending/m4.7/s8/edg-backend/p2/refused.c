#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);
struct holder {
  fn_t *cb;
  fn_t *other;
  int (*noarg)(void);
};

static long g(int x) { return x; }
static int st(int x) { return x; }
static int (*gp)(int);

CERASTES_PREDICATE bool a1(struct holder *h) { return cerastes_owns_block(h) && h->cb == (fn_t *)g; }
CERASTES_PREDICATE bool a3(struct holder *h) { return cerastes_owns_block(h) && h->cb == h->other; }
CERASTES_PREDICATE bool a4(struct holder *h) { return cerastes_owns_block(h) && !(h->cb == st); }
CERASTES_PREDICATE bool a5(struct holder *h) { return cerastes_owns_block(h) && h->cb == gp; }
CERASTES_PREDICATE bool a6(struct holder *h) { return cerastes_owns_block(h) && (h->cb == st || h->cb == NULL); }
CERASTES_PREDICATE bool a7(struct holder *h) { return cerastes_owns_block(h) && h->cb == st && h->cb != st; }
CERASTES_PREDICATE bool a8(struct holder *h) { return cerastes_owns_block(h) && (*h).cb == st; }
int main(void);
CERASTES_PREDICATE bool a9(struct holder *h) { return cerastes_owns_block(h) && h->noarg == main; }

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = st;
  h->other = st;
  CERASTES_FOLD(a1(h));
  CERASTES_FOLD(a3(h));
  CERASTES_FOLD(a4(h));
  CERASTES_FOLD(a5(h));
  CERASTES_FOLD(a6(h));
  CERASTES_FOLD(a7(h));
  CERASTES_FOLD(a8(h));
  CERASTES_FOLD(a9(h));
  return 0;
}
