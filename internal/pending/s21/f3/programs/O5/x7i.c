#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

static struct mid g = { NULL, 0 };

int main(void)
{
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(g.b == NULL || g.b->x == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (g.b != NULL) {
        free(g.b);
        g.b = NULL;
      }
      j = j + 1;
    }
    if (off) {
      if (g.b != NULL) { free(g.b->x); g.b->x = NULL; }
    }
    i = i + 1;
  }
  return 0;
}
