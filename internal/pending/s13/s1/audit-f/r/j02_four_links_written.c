#include <cerastes.h>
#include <stdlib.h>
struct tri { CERASTES_OWNING struct tri *a; CERASTES_OWNING struct tri *b; CERASTES_OWNING struct tri *c; CERASTES_OWNING struct tri *d; int v; };
void t3(struct tri *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void f(struct tri *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct tri *x = n->a; struct tri *y = n->d;
  if (x == NULL || y == NULL) abort();
  x->v = 1; y->v = 2;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_FOLD(cerastes_owns_block(y));
  t3(n);
  abort();
}
