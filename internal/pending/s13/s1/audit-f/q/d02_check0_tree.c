#include <cerastes.h>
#include <stdlib.h>
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
void taket(struct tree *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void twot(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(struct tree *t) CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{ struct tree *x = t->left; struct tree *y = t->right;
  if (x == NULL || y == NULL) abort();
  x->value = 1; y->value = 2;
  taket(t);
  CERASTES_CHECK(0);
  abort();
}
