#include <cerastes.h>
#include <stdlib.h>
struct account { int number; int balance; };
struct account *g1(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static struct account s = {1, 2}; return &s; }
struct account *g2(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static struct account s = {1, 2}; return &s; }
void f(void)
{
  struct account *c = g1();
  struct account *d = g2();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (c == d || i == 0) && cerastes_owns(*c))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { c->balance = 1; c = d; i = i + 1; }
}
