#include <cerastes.h>
#include <stdlib.h>
struct account { const int number; int balance; };
void f(void)
{
  struct account a[2] = {{1, 0}, {2, 0}};
  struct account *c = &a[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && (c == &a[0] || c == &a[1]) && cerastes_owns(*c))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { c->balance = 1; c = &a[1]; i = i + 1; }
}
