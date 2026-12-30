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
  int *p = NULL;
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL && cerastes_owns_block(a.b))
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  CERASTES_INVARIANT(a.b->x == p)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int *q = a.b->x;
    if (q != NULL) { *q = i; }
    free(p);
    p = (int *)calloc(1, sizeof(int));
    a.b->x = p;
    z = i;
    i = i + 1;
  }
  free(p);
  a.b->x = NULL;
  free(a.b);
  a.b = NULL;
  return *pz;
}
int main(void) { return f(); }
