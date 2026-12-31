#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
struct mid g;
void step(void)
  CERASTES_REQUIRES(cerastes_owns(g))
  CERASTES_ENSURES(cerastes_owns(g))
{
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g.b != NULL) { g.b->k = i; }
    z = i;
    i = i + 1;
  }
}
int main(void) { g.b = (struct leaf *)calloc(1, sizeof(struct leaf)); step(); free(g.b); g.b = NULL; return 0; }
