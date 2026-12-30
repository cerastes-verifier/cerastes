#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct triple { int m0; int m1; int m2; };
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  int v = p->m0;
  (void)v;
}
void watch2(struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  free(p);
}
