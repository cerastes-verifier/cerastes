#include <cerastes.h>
#include <stddef.h>
struct rec { const int tag[2]; long n; };
struct rec *make(void) CERASTES_ENSURES(r, cerastes_owns(*r));
static void keep(struct rec *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->n = 1; }
void f(int n) CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = make();
  int t = c->tag[1];
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    keep(c);
    i++;
  }
  CERASTES_CHECK(c->tag[1] == t);
}
