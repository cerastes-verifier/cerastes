#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

static struct mid g = { NULL, 0 };

int main(void)
{
  g.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int off = 0;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (off) {
      if (g.b != NULL) { free(g.b->x); g.b->x = NULL; }
    }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (g.b != NULL) { s = g.b->k; }
      g.m = j;
      j = j + 1;
    }
    if (g.b != NULL) {
      free(g.b);
      g.b = NULL;
    }
    i = i + 1;
  }
  return s != 0;
}
