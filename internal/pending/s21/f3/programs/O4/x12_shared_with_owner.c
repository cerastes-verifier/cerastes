// WRONG (double free): a.b->x and the owning local o are one block; the loop frees a.b->x, the function frees o
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int *o CERASTES_OWNING = (int *)calloc(1, sizeof(int));
  a.b->x = o;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (o != NULL) { *o = i; }
    if (a.b != NULL) {
      free(a.b->x);
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  free(o);
  return 0;
}
