#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  struct mid *w CERASTES_OWNING = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL)
  CERASTES_INVARIANT(v != NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) { w = v; v = NULL; goto out; }
    i = i + 1;
  }
  out: if (v != NULL) { free(v->b); free(v); } if (w != NULL) { free(w->b); free(w); }
  return 0;
}
int main(void) { return f(); }
