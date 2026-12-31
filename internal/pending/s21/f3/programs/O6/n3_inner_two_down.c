#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && off == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (off && a.b != NULL) { free(a.b->x); a.b->x = NULL; }
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      int k = 0;
      CERASTES_INVARIANT(0 <= k && k <= 1)
      CERASTES_DECREASES(1 - k)
      while (k < 1) { if (a.b != NULL) { free(a.b); a.b = NULL; } k = k + 1; }
      j = j + 1;
    }
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b); a.b = NULL; }
  return 0;
}
int main(void) { return f(); }
