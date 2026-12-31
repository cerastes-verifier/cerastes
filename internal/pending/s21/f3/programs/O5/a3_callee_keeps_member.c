#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

void touch(struct leaf *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->x == cerastes_old(p->x))
{
  p->k = 1;
}

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  int *cur = &z;
  int **pc = &cur;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL && cur == &z)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    cur = &z;
    **pc = i;
    touch(a.b);
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
