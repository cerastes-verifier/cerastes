#include <cerastes.h>
#include <stdlib.h>
struct account { int number; int balance; };
struct account *next_account(void) CERASTES_ENSURES(r, cerastes_owns(*r))
{ static struct account s = {1, 2}; return &s; }
void f(void)
{
  struct account *c = next_account();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*c))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { c->balance = 1; c = next_account(); i = i + 1; }
}
