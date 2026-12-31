#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

void look(int **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp))
{
  (void)pp;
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
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_INVARIANT(cur == &z)
  CERASTES_INVARIANT(a.b == NULL || a.b->x == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    **pc = i;
    if (a.b != NULL) {
      look(&a.b->x);
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  return 0;
}
