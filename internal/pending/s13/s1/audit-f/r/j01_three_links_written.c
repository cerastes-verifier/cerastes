#include <cerastes.h>
#include <stdlib.h>
struct tri { CERASTES_OWNING struct tri *a; CERASTES_OWNING struct tri *b; CERASTES_OWNING struct tri *c; int v; };
void t3(struct tri *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void f(struct tri *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct tri *x = n->a; struct tri *y = n->b; struct tri *z = n->c;
  if (x == NULL || y == NULL || z == NULL) abort();
  x->v = 1; y->v = 2; z->v = 3;
  CERASTES_FOLD(cerastes_owns_block(x));
  CERASTES_FOLD(cerastes_owns_block(y));
  CERASTES_FOLD(cerastes_owns_block(z));
  t3(n);
  abort();
}
