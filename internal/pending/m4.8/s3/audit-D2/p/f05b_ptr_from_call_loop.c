#include <cerastes.h>
#include <stdlib.h>
struct account { const int number; int balance; };
struct account *next_account(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ return (struct account *)calloc(1, sizeof(struct account)); }
void f(void)
{
  struct account *c = next_account();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (c == NULL || cerastes_owns_block(c)))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { free(c); c = next_account(); i = i + 1; }
  free(c);
}
