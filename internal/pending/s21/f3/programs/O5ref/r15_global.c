// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct mid g = { NULL, 0 };
static int z = 0;
static int *cur = NULL;
int f(void)
    CERASTES_REQUIRES(cerastes_owns(g) && g.b == NULL && cerastes_owns(cur))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_owns(cur))
{
  g.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (g.b == NULL) { return 0; }
  int **pc = &cur;
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(pc == &cur)
  CERASTES_INVARIANT(i == 0 || g.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pc = NULL;
    *pc = q;
    if (g.b != NULL) { q = g.b->x; free(g.b); g.b = NULL; }
    i = i + 1;
  }
  if (g.b != NULL) { free(g.b->x); free(g.b); g.b = NULL; }
  return 0;
}
int main(void) { return f(); }
