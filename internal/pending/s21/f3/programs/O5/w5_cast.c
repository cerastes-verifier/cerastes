#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  struct leaf **pb = (struct leaf **)(void *)&a;
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      if (off) { free(a.b->x); }
      free(a.b);
      a.b = NULL;
    }
    struct leaf *t = (struct leaf *)calloc(1, sizeof(struct leaf));
    if (t != NULL) {
      t->x = (int *)malloc(sizeof(int));
      *pb = t;
    }
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); }
  free(a.b);
  a.b = NULL;
  return 0;
}
