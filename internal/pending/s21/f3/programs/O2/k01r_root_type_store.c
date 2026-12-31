// k01r_root_type_store.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (v->b != NULL) { v->b->k = 7; }
  struct mid *w = NULL;
  struct mid **pw = &w;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pw == &w)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pw = NULL;
    if (v->m > 100) {
      i = 2;
    }
    i = i + 1;
  }
  int r = 0;
  if (v->b != NULL) {
    r = v->b->k;
    CERASTES_CHECK(r == 7);
    free(v->b->x);
    free(v->b);
  }
  free(v);
  v = NULL;
  return r;
}
