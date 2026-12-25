#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f11(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* p = cond ? h : p */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  p = c ? h : p;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 2) p = p->next;
}
void f12(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* if (c) p = h; */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  if (c) p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 2) p = p->next;
}
void f13(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* p = NULL; starts over with null: G before */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  p = NULL;
  if (p != NULL) p->value = c;
}
void f14(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* the walk goes on from its own cursor */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 2) p = p->next;
  if (p != NULL) p->value = c;
}
int f15(struct node *h, int c) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* return between two mentions reads the cursor */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL && p->value != 1) p = p->next;
  if (p != NULL) return p->value;
  return p == NULL;
}
