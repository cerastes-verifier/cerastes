#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
static struct mid *g CERASTES_OWNING;
int main(void)
{
  g = (struct mid *)calloc(1, sizeof(struct mid)); if (g == NULL) { return 0; }
  g->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (g->b != NULL) { g->b->x = (int *)malloc(sizeof(int)); free(g->b->x); }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) { free(g->b); g->b = NULL; }
    z = i;
    i = i + 1;
  }
  free(g->b);
  g->b = NULL;
  free(g); g = NULL;
  return 0;
}
