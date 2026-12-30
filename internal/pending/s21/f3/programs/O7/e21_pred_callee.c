#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
CERASTES_PREDICATE bool cell(int *p) { return cerastes_owns(*p); }
static void bump(int *p)
  CERASTES_REQUIRES(cell(p))
  CERASTES_ENSURES(cell(p))
{ CERASTES_UNFOLD(cell(p)); *p = 5; CERASTES_FOLD(cell(p)); }
int main(void)
{
  struct mid a = { NULL, 0 };
  a.b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a.b != NULL) { a.b->k = 1; }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (a.b != NULL) { CERASTES_FOLD(cell(&a.b->k)); bump(&a.b->k); CERASTES_UNFOLD(cell(&a.b->k)); }
    z = i;
    i = i + 1;
  }
  free(a.b);
  a.b = NULL;
  return 0;
}
