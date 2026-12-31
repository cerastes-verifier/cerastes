// g05u_root_arr_uaf.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; int arr[4]; };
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
  while (i < 3) {
    if (v != NULL) {
      if (v->b != NULL) {
        free(v->b->x);
        free(v->b);
        v->b->arr[1] = i;
      }
      free(v);
      v = NULL;
    }
    i = i + 1;
  }
  return 0;
}
