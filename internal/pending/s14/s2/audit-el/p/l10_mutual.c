#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct folder;
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; int v; };
struct folder { CERASTES_OWNING struct item *items; int n; };
void li(struct item *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{ }
void lf(struct folder *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{ }
int f(struct folder *d, struct item *i, int k)
    CERASTES_REQUIRES(d != NULL && cerastes_owns_block(d))
    CERASTES_REQUIRES(i != NULL && cerastes_owns_block(i))
    CERASTES_ENSURES(i != NULL && cerastes_owns_block(i))
    CERASTES_ENSURES(d != NULL && cerastes_owns_block(d))
{
  li(i);
  lf(d);
  int a = 0;
  CERASTES_INVARIANT(0 <= a)
  CERASTES_DECREASES(k - a)
  for (; a < k; a++) { if (a == 3) { return a; } }
  return 0;
}
