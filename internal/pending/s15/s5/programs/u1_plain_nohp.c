#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
struct in { int x; };
struct outer { struct in k; int m; };
struct outer *mk(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));
static void f(struct outer *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->m = 0; }
void g(void)
{
  struct in *q;
  struct outer *o = mk();
  if (o == NULL) { return; }
  q = &o->k;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { f(o); if (q->x == 7) { i = 2; } i++; }
}
