// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  struct leaf *o = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (o == NULL) { free(a.b); a.b = NULL; return 0; }
  int *q = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b != NULL && o != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    q = a.b->x;
    struct leaf *t = a.b;
    a.b = o;
    o = t;
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
  free(o->x);
  free(o);
  return 0;
}
int main(void) { return f(); }
