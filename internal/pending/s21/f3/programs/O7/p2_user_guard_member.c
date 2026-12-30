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
  int done = 0;
  int *pd = &done;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(done == 0 || done == 1)
  CERASTES_INVARIANT(done == 1 || (a.b != NULL && cerastes_owns_block(a.b)))
  CERASTES_INVARIANT(done == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1 && done == 0) { free(a.b); a.b = NULL; done = 1; }
    i = i + 1;
  }
  if (*pd == 0) { free(a.b); a.b = NULL; }
  return 0;
}
int main(void) { return f(); }
