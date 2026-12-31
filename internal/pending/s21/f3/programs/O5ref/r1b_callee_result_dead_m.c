// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct leaf *make(void)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns_block(r) && r->x == NULL))
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  return l;
}
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || i == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { free(a.b); a.b = NULL; }
    a.b = make();
    if (a.b != NULL) { if (i > 5) { free(a.b->x); a.b->x = NULL; } free(a.b); a.b = NULL; }
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
  return 0;
}
int main(void) { return f(); }
