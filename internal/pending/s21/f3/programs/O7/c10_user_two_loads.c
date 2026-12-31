#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
struct hold { struct leaf *p; };
struct top { struct hold *h; int n; };
void g(struct top *t, struct top *u)
  CERASTES_REQUIRES(cerastes_owns(*t) && cerastes_owns(*t->h) && t->h->p != NULL && cerastes_owns_block(t->h->p) && cerastes_owns(*u))
  CERASTES_REQUIRES(t->h->p->k == 7)
  CERASTES_ENSURES(cerastes_owns(*t) && cerastes_owns(*t->h) && t->h->p != NULL && cerastes_owns_block(t->h->p) && cerastes_owns(*u))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*t) && cerastes_owns(*t->h) && t->h->p != NULL && cerastes_owns_block(t->h->p) && cerastes_owns(*u))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    u->h = NULL;
    i = i + 1;
  }
  CERASTES_CHECK(t->h->p->k == 7);
}
int main(void) { return 0; }
