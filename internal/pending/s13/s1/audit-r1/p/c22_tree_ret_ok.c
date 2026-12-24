#include <cerastes.h>
#include <stdlib.h>
struct rec { int id; };
struct tn { CERASTES_OWNING struct tn *l; CERASTES_OWNING struct tn *r; CERASTES_OWNING struct rec *p; };
struct tree { CERASTES_OWNING struct tn *root; };
struct rec *f(struct tree *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->root != NULL) CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct tn *h = s->root; struct tn *m = h->r; if (m == NULL) abort(); struct rec *k = m->p; if (k != NULL) k->id = 2;
  struct rec *x = h->p; if (x == NULL) abort(); x->id = 1; h->p = NULL;
  return x;
}
