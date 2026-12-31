#include <cerastes.h>
#include <stddef.h>
struct rec { const int tag[2]; long n; };
struct rec *make(void) CERASTES_ENSURES(r, cerastes_owns(*r));
void f(int n) CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = make();
  struct rec *d = make();
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && cerastes_owns(*d) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    c->n = i;
    i++;
  }
  d->n = 2;
}
