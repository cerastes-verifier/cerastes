// WRONG (leak): the closure stays out (the loop does not use x); the function holds x's block by q; only the `return` in the loop drops it
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(int n)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->x = (int *)malloc(sizeof(int));
  int *q = a.b->x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      free(a.b);
      a.b = NULL;
      if (n == 7) {
        return 1;
      }
    }
    i = i + 1;
  }
  free(q);
  return 0;
}
