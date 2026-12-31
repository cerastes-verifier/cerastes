// right: a.b->x is null and unused; the loop uses the member x of ANOTHER structure, every iteration
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct leaf p = { NULL, 0 };
  p.x = (int *)malloc(sizeof(int));
  if (p.x == NULL) { return 0; }
  *p.x = 0;
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { free(p.x); p.x = NULL; return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_INVARIANT(p.x != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *p.x = i;
    if (a.b != NULL) {
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  free(p.x);
  p.x = NULL;
  return 0;
}
