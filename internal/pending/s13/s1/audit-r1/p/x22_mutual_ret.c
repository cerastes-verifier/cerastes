#include <cerastes.h>
#include <stdlib.h>
struct rec { int id; };
struct B;
struct A { CERASTES_OWNING struct B *b; CERASTES_OWNING struct rec *p; };
struct B { CERASTES_OWNING struct A *a; int v; };
struct top { CERASTES_OWNING struct A *root; };
struct rec *f(struct top *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->root != NULL) CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct A *h = s->root; struct B *m = h->b; if (m == NULL) abort(); m->v = 1;
  struct rec *x = h->p; if (x == NULL) abort(); x->id = 1;
  return x; /*ERR*/
}
