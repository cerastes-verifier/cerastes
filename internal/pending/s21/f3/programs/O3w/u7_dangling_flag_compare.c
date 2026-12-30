// u7_dangling_flag_compare.c: right: x freed (never null); a comparison of x under a flag that is 0
#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(int flag)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int off = 0;
  a.b->x = (int *)malloc(sizeof(int));
  if (a.b->x == NULL) { free(a.b); return 0; }
  *a.b->x = 1;
  free(a.b->x);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(i == 0 || a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      if (off) { if (a.b->x != NULL) { a.m = 1; } }
      free(a.b);
      a.b = NULL;
    }
    i = i + 1;
  }
  return 0;
}
