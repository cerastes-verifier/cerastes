#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
int f(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p) && *p == 0)
  CERASTES_ENSURES(cerastes_owns(*p))
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int *q = (int *)calloc(1, sizeof(int)); if (q != NULL) { *p = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns(*p) && (*p == 0 || cerastes_owns_block(q)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1 && *p != 0) { free(q); *p = 0; } if (i == 2) { break; } free(a.b); a.b = (struct leaf *)calloc(1, sizeof(struct leaf)); if (a.b != NULL) { a.b->k = i; }
    i = i + 1;
  }
  if (*p != 0) { free(q); }
  free(a.b);
  a.b = NULL;
  return 0;
}
int main(void) { int q = 0; return f(&q); }
