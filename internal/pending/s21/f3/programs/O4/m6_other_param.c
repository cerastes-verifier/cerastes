// right: a.b->x is null and unused; the loop reads *p->x of a parameter
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(struct leaf *p)
    CERASTES_REQUIRES(cerastes_owns_block(p) && p->x != NULL)
    CERASTES_ENSURES(r, cerastes_owns_block(p))
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_INVARIANT(p->x != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *p->x = i;
    if (a.b != NULL) {
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  return 0;
}
