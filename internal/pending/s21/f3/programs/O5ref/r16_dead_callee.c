// expect: verified
#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(struct leaf *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_REQUIRES(s->x == NULL || cerastes_owns_block(s->x))
    CERASTES_ENSURES(cerastes_owns(*s))
    CERASTES_ENSURES(s->x == NULL || cerastes_owns_block(s->x))
{
  s->k = 1;
}
int f(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b == NULL) { return 0; }
  int off = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(off == 0 && (i == 0 || a.b == NULL))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { if (off) { touch(a.b); } free(a.b); a.b = NULL; }
    i = i + 1;
  }
  if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
  return 0;
}
int main(void) { return f(); }
