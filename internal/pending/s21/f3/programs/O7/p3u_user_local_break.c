#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct leaf *p = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (p == NULL) { return 0; }
  p->k = 7;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(p != NULL && cerastes_owns_block(p))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) { free(p); p = NULL; break; }
    CERASTES_CHECK(p->k == 7);
    i = i + 1;
  }
  free(p);
  return 0;
}
int main(void) { return f(); }
