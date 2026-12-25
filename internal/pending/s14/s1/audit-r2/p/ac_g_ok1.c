#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int g01_two_for(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p;
  int k;
  int z = 0;
  CERASTES_INVARIANT(OWN(p) && 0 <= k && k <= 5)
  for (k = 0, p = h; p != NULL; p = p->next) { if (k < 5) k++; }
  z = k;
  CERASTES_INVARIANT(OWN(p) && 0 <= k && k <= 5)
  for (k = 0, p = h; p != NULL && p->value != 2; p = p->next) { if (k < 5) k++; }
  return z;
}
void g03_slot(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  if (c)
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != c) p = p->next;
  else
    return;
}
void g03b_slot(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  if (c)
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != c) p = p->next;
  else
    return;
  if (p != NULL) p->value = 1;
}
void g04_two(struct node *h, struct node *o) CERASTES_REQUIRES(OWN(h) && OWN(o)) CERASTES_ENSURES(OWN(h) && OWN(o))
{
  struct node *p = h;
  struct node *q = o;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  CERASTES_INVARIANT(OWN(q))
  while (q != NULL && q->value != 1) q = q->next;
  if (p != NULL && q != NULL) { p->value = q->value; }
}
