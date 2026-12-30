#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct leaf *p = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (p == NULL) { return 0; }
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(p != NULL)
  CERASTES_INVARIANT(i >= 2 || cerastes_owns_block(p))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z = i;
    if (i == 1) { free(p); }
    i = i + 1;
  }
  return *pz;
}
int main(void) { return f(); }
