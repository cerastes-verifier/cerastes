#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
struct tr { CERASTES_OWNING struct tr *l; CERASTES_OWNING struct tr *r; int v; };
void t2(struct tr *t, int k) CERASTES_REQUIRES(OWN(t)) CERASTES_ENSURES(OWN(t)) /* F: the condition's chain looks left, body goes right: null */
{
  struct tr *c = t;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->l != NULL && c->l->v != k) { c = c->r; } /* F invariant-preserved */
}
