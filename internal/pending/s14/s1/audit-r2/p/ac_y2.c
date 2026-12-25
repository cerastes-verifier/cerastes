#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int geti(const int *q) CERASTES_REQUIRES(cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*q)) { return *q; }
void a(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->value != 7 && geti(&c->value) != k) { c = c->next; }
}
void b(struct node *h, int k) CERASTES_REQUIRES(OWN(h) && 0 <= k) CERASTES_ENSURES(OWN(h)) /* two loops deep, both conditions */
{
  CERASTES_INVARIANT(OWN(h) && 0 <= k)
  CERASTES_DECREASES(k)
  while (k > 0) {
    struct node *p;
    k--;
    CERASTES_INVARIANT(OWN(p))
    for (p = h; p != NULL && p->value != k; p = p->next) { if (p->value == 77) continue; if (p->value == 78) return; }
    if (p == NULL) break;
  }
}
