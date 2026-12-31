#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int z = 0;
  int *pz = &z;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || cerastes_owns_block(a.b))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    z = i;
    if (i == 1) { free(a.b); }
    i = i + 1;
  }
  a.b = NULL;
  return *pz == 9;
}
