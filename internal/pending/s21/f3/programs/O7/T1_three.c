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
  struct mid c = { NULL, 0 };
  struct mid e = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  c.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  e.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { a.b->k = i; }
    if (c.b != NULL) { c.b->k = i; }
    if (e.b != NULL) { e.b->k = i; }
    z = i;
    i = i + 1;
  }
  free(a.b); a.b = NULL;
  free(c.b); c.b = NULL;
  free(e.b); e.b = NULL;
  return 0;
}
