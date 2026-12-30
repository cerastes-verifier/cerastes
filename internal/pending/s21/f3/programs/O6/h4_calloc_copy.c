#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
struct top { struct mid *c CERASTES_OWNING; int n; };
int f(void)
{
  struct top a = { NULL, 0 };
  a.c = (struct mid *)calloc(1, sizeof(struct mid));
  if (a.c == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.c != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(a.c->b);
    a.c->b = (struct leaf *)calloc(1, sizeof(struct leaf));
    if (a.c->b != NULL) { int *q = a.c->b->x; a.c->b->k = (q == NULL) ? 1 : 0; }
    i = i + 1;
  }
  free(a.c->b);
  free(a.c);
  a.c = NULL;
  return 0;
}
int main(void) { return f(); }
