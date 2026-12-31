#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int f(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p) && *p == 0)
  CERASTES_ENSURES(cerastes_owns(*p))
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < 3)
  CERASTES_INVARIANT(cerastes_owns(*p) && *p == i)
  CERASTES_DECREASES(3 - i)
  do {
    free(a.b);
    a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
    i = i + 1;
    *p = i;
    if (i == 2) { free(a.b); a.b = NULL; goto out; }
  } while (i < 3);
out:
  free(a.b);
  a.b = NULL;
  return 0;
}
int main(void) { int q = 0; return f(&q); }
