#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a;
  a.m = 0;
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL && cerastes_owns_block(a.b))
  CERASTES_INVARIANT(i != 0 || a.b->x == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) { int *q = a.b->x; a.b->k = (q == NULL) ? 1 : 0; }
    a.b->x = &z;
    z = i;
    i = i + 1;
  }
  a.b->x = NULL;
  free(a.b);
  a.b = NULL;
  return z;
}
int main(void) { return f(); }
