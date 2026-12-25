#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f05(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* F: freed node leaves by the switch's break */
{
  struct node *p = h;
  switch (k) {
    case 1:
      CERASTES_INVARIANT(OWN(p))
      while (p != NULL && p->value != 1) p = p->next;
      if (p != NULL) { free(p); break; } /* F */
      [[fallthrough]];
    case 2:
      if (p != NULL) p->value = 3;
      break;
    default:
      return;
  }
}
void f05v(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h)) /* vacuity */
{
  struct node *p = h;
  int z = k;
  switch (k) {
    case 1:
      CERASTES_INVARIANT(OWN(p))
      while (p != NULL && p->value != 1) p = p->next;
      if (p == NULL) break;
      [[fallthrough]];
    case 2:
      if (p != NULL) p->value = 3;
      break;
    default:
      return;
  }
  CERASTES_CHECK(z == 2); /* F: z may be 1 */
}
void f06v(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  do {
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) { p = p->next; }
    if (k == 7) break;
    if (p != NULL) p->value = 3;
    if (k == 8) { free(h); break; } /* F: lent */
  } while (0);
  CERASTES_CHECK(k != 7); /* F */
}
void f07(struct node *h, int k) CERASTES_REQUIRES(OWN(h) && 0 <= k) CERASTES_ENSURES(OWN(h))
{
  CERASTES_INVARIANT(OWN(h) && 0 <= k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *p = h;
    CERASTES_INVARIANT(OWN(p))
    for (; p != NULL && p->value != 1; p = p->next) { }
    if (p != NULL && k == 3) { free(p); continue; } /* F: the continue passes the place with p freed */
    if (p != NULL && k == 4) { free(p); break; } /* F */
    if (p != NULL && k == 5) { free(p); return; } /* F */
    if (p != NULL) p->value = 2;
  }
}
