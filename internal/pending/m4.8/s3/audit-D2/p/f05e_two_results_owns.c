#include <cerastes.h>
#include <stdlib.h>
struct account { int number; int balance; };
struct account *a1(struct account *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(r, r == p && cerastes_owns(*r))
{ return p; }
void f(struct account *p, struct account *q) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
{
  struct account *c = a1(p);
  struct account *d = a1(q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*c))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { c->balance = 1; i = i + 1; }
  d->balance = 3;
}
