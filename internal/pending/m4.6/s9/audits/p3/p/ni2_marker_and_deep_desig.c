#include <cerastes.h>
#include <stddef.h>
struct leaf { char *x; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
void look(struct mid *a CERASTES_NOT_INVALIDATING, char *q)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->b != NULL)
    CERASTES_ENSURES(cerastes_owns(*a) && a->b != NULL && a->b->x == q);
int use(struct mid *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->b != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*a) && r == 0)
{
  char y[1] = {0};
  look(a, &y[0]);
  a->b->x = NULL;
  return 1;
}
