#include <cerastes.h>
#include <stdlib.h>
struct account { int number; int balance; };
struct account *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ return (struct account *)calloc(1, sizeof(struct account)); }
void f(void)
{
  struct account *c = get();
  struct account *d = get();
  if (c != NULL && d != NULL) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*c))
    CERASTES_DECREASES(2 - i)
    while (i < 2) { c->balance = 1; i = i + 1; }
  }
  free(c); free(d);
}
