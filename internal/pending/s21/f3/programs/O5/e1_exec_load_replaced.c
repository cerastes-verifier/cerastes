#include <cerastes.h>
#include <stdlib.h>

struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int n = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(0 <= n && n <= i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) {
      int *t = a.b->x;
      if (t == NULL) { n = n + 1; }
      free(a.b);
    }
    a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return n;
}
