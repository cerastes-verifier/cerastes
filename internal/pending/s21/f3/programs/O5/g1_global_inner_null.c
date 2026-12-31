#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

static struct mid g = { NULL, 0 };

void f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (g.b != NULL) {
      free(g.b->x);
      free(g.b);
      g.b = NULL;
    }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      if (g.b == NULL) { g.b = NULL; }
      j = j + 1;
    }
    i = i + 1;
  }
}

int main(void)
{
  f();
  return 0;
}
