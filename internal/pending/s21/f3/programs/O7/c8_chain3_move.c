#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
struct top { struct mid *c CERASTES_OWNING; int n; };
int f(void)
{
  struct top *v CERASTES_OWNING = (struct top *)calloc(1, sizeof(struct top));
  if (v == NULL) { return 0; }
  v->c = (struct mid *)calloc(1, sizeof(struct mid));
  struct top *w CERASTES_OWNING = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(w == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 2) { w = v; v = NULL; break; }
    i = i + 1;
  }
  if (v != NULL) { free(v->c); free(v); }
  if (w != NULL) { free(w->c); free(w); }
  return 0;
}
int main(void) { return f(); }
