#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void r04_do(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  CERASTES_DECREASES(cerastes_owns_block(c))
  do { if (c->next != NULL) c = c->next; } while (c->next != NULL);
}
void r05_inner_cond(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i)
    CERASTES_DECREASES(100 - i)
    while (i < c->value) i++;
    c = c->next;
  }
}
void r05b_inner_cond(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL) {
    int i = 0;
    CERASTES_INVARIANT(OWN(c) && c != NULL && 0 <= i)
    CERASTES_DECREASES(100 - i)
    while (i < c->value) i++;
    c = c->next;
  }
}
void r04b_do(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  CERASTES_DECREASES(1)
  do { c->value = 1; } while (c->next != NULL);
}
void r06_in_switch(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  struct node **pp = &h;
  CERASTES_INVARIANT(OWN(c) && 0 <= k)
  while (c != NULL && *pp != NULL) c = c->next;
}
void r07_field_ptr(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && *&c->value != 3 && (*c).value != 4) c = c->next;
}
