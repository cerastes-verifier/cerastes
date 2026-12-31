// e06f_for_step_root_ok.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || v == NULL)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; v = NULL) {
    i = i + 1;
    if (v != NULL) {
      if (v->b != NULL) {
        free(v->b->x);
        free(v->b);
      }
      free(v);
    }
  }
  return 0;
}
