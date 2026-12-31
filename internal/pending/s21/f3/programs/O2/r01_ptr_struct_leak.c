// r01_ptr_struct_leak.c
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  a.b->x = (int *)malloc(sizeof(int));
  if (a.b->x != NULL) { *a.b->x = 1; }
  a.b->k = 5;
  int i = 0;
  struct mid *pa = &a;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pa == &a)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (pa->b != NULL) {
      free(pa->b->x);
      pa->b = NULL;
    }
    i = i + 1;
  }
  return 0;
}
