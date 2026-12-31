// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void drop(struct leaf *l)
    CERASTES_REQUIRES(cerastes_owns_block(l))
{
  free(l);
}
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int z = 0;
  int *cur = &z;
  int **pc = &cur;
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cur == &z && pc == &cur)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pc = &z;
    if (a.b != NULL) { q = a.b->x; drop(a.b); a.b = NULL; }
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
  return 0;
}
int main(void) { return f(); }
