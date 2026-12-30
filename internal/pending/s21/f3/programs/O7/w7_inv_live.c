#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int z = 0;
  touch(&z);
  CERASTES_CHECK(a.b == NULL || a.b->k == 0);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a.b == NULL || a.b->k == 0)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { a.b->k = 1; } if (i == 9) { a.b = NULL; }
    z = i;
    i = i + 1;
  }
  free(a.b); a.b = NULL;
  return 0;
}
