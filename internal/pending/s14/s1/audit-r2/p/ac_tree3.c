#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
struct tr { CERASTES_OWNING struct tr *l; CERASTES_OWNING struct tr *r; int v; };
void t3(struct tr *t, int k) CERASTES_REQUIRES(t != NULL && OWN(t)) CERASTES_ENSURES(OWN(t)) /* ok: the condition opens the left child, the body goes right */
{
  struct tr *c = t;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->l != NULL && c->l->v != k && c->r != NULL) { c = c->r; }
}
