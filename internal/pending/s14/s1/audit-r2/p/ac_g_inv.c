#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f10(struct node *h, int k) CERASTES_REQUIRES(OWN(h) && 0 <= k) CERASTES_ENSURES(OWN(h)) /* cursor held by the enclosing loop's invariant */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p) && 0 <= k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    CERASTES_INVARIANT(OWN(p) && 0 <= k)
    while (p != NULL && p->value != 1) p = p->next;
  }
}
void f10c(struct node *h, int k) CERASTES_REQUIRES(OWN(h) && 0 <= k) /* and then all is dropped: F leak */
{
  struct node *p = h;
  CERASTES_INVARIANT(OWN(p) && 0 <= k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    CERASTES_INVARIANT(OWN(p) && 0 <= k)
    while (p != NULL && p->value != 1) p = p->next;
  }
  CERASTES_INVARIANT(OWN(p))
  while (p != NULL) { struct node *x = p->next; free(p); p = x; }
}
