#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.b);
    struct mid t = { NULL, 0 };
    t.b = (struct leaf *)calloc(1, sizeof(struct leaf));
    a = t;
    if (a.b != NULL) { int *q = a.b->x; a.b->k = q == NULL; }
    i = i + 1;
  }
  free(a.b);
  return 0;
}
int main(void) { return f(); }
