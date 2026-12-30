#include <cerastes.h>
#include <stdlib.h>
struct leaf { int *x CERASTES_OWNING; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
static void touch(int *p)
  CERASTES_REQUIRES(cerastes_owns(*p))
  CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
{ (void)p; }
static void keepv(struct mid **pv)
  CERASTES_REQUIRES(cerastes_owns(*pv))
  CERASTES_ENSURES(cerastes_owns(*pv) && *pv == cerastes_old(*pv))
{ (void)pv; }
int main(void)
{
  struct mid *v CERASTES_OWNING = (struct mid *)calloc(1, sizeof(struct mid)); keepv(&v); if (v == NULL) { return 0; }
  v->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (v->b != NULL) { v->b->x = (int *)malloc(sizeof(int)); free(v->b->x); }
  int z = 0;
  touch(&z);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) { free(v->b); v->b = NULL; }
    z = i;
    i = i + 1;
  }
  free(v->b);
  v->b = NULL;
  free(v); v = NULL;
  return 0;
}
