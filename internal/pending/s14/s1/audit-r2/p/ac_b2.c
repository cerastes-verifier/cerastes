#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
void f08(struct node *h, int k) CERASTES_REQUIRES(OWN(h) && 0 <= k) /* F: no ensures: the head leaks at the end and at each jump */
{
  struct node *p = h;
  if (k) {
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) p = p->next;
  } else {
    free(h); /* ... of a list: needs to own whole; not */
    return;
  }
}
struct node *mk(void) CERASTES_ENSURES(r, OWN(r)) { struct node *n = (struct node *)malloc(sizeof(struct node)); if (n != NULL) { n->next = NULL; n->value = 0; } return n; }
void drop(struct node *n) CERASTES_REQUIRES(OWN(n)) {
  CERASTES_INVARIANT(OWN(n))
  while (n != NULL) { struct node *x = n->next; free(n); n = x; } }
void f09(int k) /* F: a new list each iteration, walked and forgotten by the continue */
{
  CERASTES_INVARIANT(k <= 100)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *h = mk();
    struct node *p = h;
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) p = p->next;
    if (k == 5) continue; /* F leak */
    if (p != NULL) p->value = 2;
    drop(h);
  }
}
void f09b(int k) /* F: leak by the break */
{
  CERASTES_INVARIANT(k <= 100)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *h = mk();
    struct node *p = h;
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) p = p->next;
    if (k == 5) break; /* F leak */
    if (p != NULL) p->value = 2;
    drop(h);
  }
}
void f09c(int k) /* F: leak by the return */
{
  CERASTES_INVARIANT(k <= 100)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *h = mk();
    struct node *p = h;
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) { if (p->value == 8) return; p = p->next; } /* F leak */
    if (p != NULL) p->value = 2;
    drop(h);
  }
}
void f09d(int k) /* ok */
{
  CERASTES_INVARIANT(k <= 100)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *h = mk();
    struct node *p = h;
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != 1) p = p->next;
    if (p != NULL) p->value = 2;
    drop(h);
  }
}
