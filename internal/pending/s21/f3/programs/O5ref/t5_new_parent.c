// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static struct leaf *make2(void)
    CERASTES_ENSURES(r, r == NULL || (cerastes_owns_block(r) && (r->x == NULL || cerastes_owns_block(r->x))))
{
  struct leaf *l = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (l != NULL) { l->x = (int *)malloc(sizeof(int)); }
  return l;
}
int f(void)
{
  struct mid a = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a.b = make2();
    if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
    i = i + 1;
  }
  return 0;
}
int main(void) { return f(); }
