// g01r_arr_ok.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; int arr[4]; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->arr[0] = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i < 2 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      a.b->arr[1] = i;
      if (i == 1) {
        free(a.b->x);
        free(a.b);
        a.b = NULL;
      }
    }
    i = i + 1;
  }
  return 0;
}
