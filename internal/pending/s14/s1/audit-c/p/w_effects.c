#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int geti(const int *q) CERASTES_REQUIRES(cerastes_reads(*q)) CERASTES_ENSURES(cerastes_reads(*q)) { return *q; }
int eat(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == *q && 0 <= r) { if (*q < 0) *q = 0; return *q; }
void a(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && geti(&c->value) != k) { c = c->next; } /* ok */
}
void b(struct node *h, int k) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (eat(&c->value) != k) { c = c->next; } /* F null */
}
void d(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->value++ < 3) { c = c->next; } /* F overflow? value unbounded: overflow */
}
void e(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && (c->value = 5) == 5) { CERASTES_CHECK(c->value == 5); CERASTES_CHECK(c->value == 6); /* F */ c = c->next; }
}
