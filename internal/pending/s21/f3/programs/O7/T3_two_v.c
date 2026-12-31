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
  struct mid *a CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  struct mid *c CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid));
  if (a == NULL || c == NULL) { free(a); free(c); return 0; }
  a->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  c->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a->b != NULL) { a->b->k = i; }
    if (c->b != NULL) { c->b->k = i; }
    z = i;
    if (i == 1) { break; }
    i = i + 1;
  }
  free(a->b); free(a);
  free(c->b); free(c);
  return 0;
}
