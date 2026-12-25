#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int a(struct node *n) CERASTES_REQUIRES(n != NULL && OWN(n)) CERASTES_ENSURES(OWN(n)) /* ok: the parameter is the cursor */
{
  CERASTES_INVARIANT(OWN(n) && n != NULL)
  while (n->next != NULL) n = n->next;
  return n->value;
}
int b(struct node *n) CERASTES_REQUIRES(n != NULL && OWN(n)) /* F: leak */
{
  CERASTES_INVARIANT(OWN(n) && n != NULL)
  for (; n->next != NULL; n = n->next) { }
  int v = n->value;
  free(n);
  return v;
}
void d(struct node *n, int k) CERASTES_REQUIRES(OWN(n) && 0 <= k) CERASTES_ENSURES(OWN(n)) /* F: outer loop's break leaves with the inner walk's node freed */
{
  CERASTES_INVARIANT(OWN(n) && 0 <= k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    k--;
    struct node *p = n;
    CERASTES_INVARIANT(OWN(p))
    while (p != NULL && p->value != k) p = p->next;
    switch (k) { case 1: if (p != NULL) { free(p); p = NULL; } break; default: if (p == NULL) continue; }
    if (p == NULL) break;
  }
}
