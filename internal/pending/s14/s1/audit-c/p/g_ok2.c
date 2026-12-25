#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void g05_switch(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  switch (k) {
    case 1:
      CERASTES_INVARIANT(OWN(p))
      while (p != NULL && p->value != 1) p = p->next;
      if (k == 1) break;
      [[fallthrough]];
    case 2:
      if (p != NULL) p->value = 3;
      break;
    default:
      return;
  }
  k = 4;
}
void g05b_switch(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  switch (k) {
    case 1:
      CERASTES_INVARIANT(OWN(p))
      while (p != NULL && p->value != 1) p = p->next;
      break;
    case 2:
      return;
    default:
      k = 3;
  }
  if (p != NULL) p->value = 3;
}
void g06_do_once(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *p = h;
  do {
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) { do { if (p->value == 2) return; } while (0); p = p->next; }
    if (k) break;
    if (k == 4) continue;
    if (p != NULL) p->value = 3;
  } while (0);
  k = 1;
}
void g07_continue(struct node *h, int k) CERASTES_REQUIRES(OWN(h) && 0 <= k) CERASTES_ENSURES(OWN(h))
{
  CERASTES_INVARIANT(OWN(h) && 0 <= k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *p = h;
    switch (k) {
      case 3:
        CERASTES_INVARIANT(OWN(p))
        for (; p != NULL && p->value != 1; p = p->next) { if (p->value == k) break; }
        if (p == NULL) continue;
        break;
      case 4: continue;
      default: break;
    }
    if (p != NULL && p->value == 9) return;
    if (p != NULL) p->value = 2;
  }
}
