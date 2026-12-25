#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void a(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  switch (k) case 1:
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) p = p->next;
}
void b(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  do CERASTES_INVARIANT(OWN(p)) while (p != NULL && p->value != 1) p = p->next; while (0);
}
void d(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  lab: CERASTES_INVARIANT(OWN(p)) while (p != NULL && p->value != 1) p = p->next;
}
