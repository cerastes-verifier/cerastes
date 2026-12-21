#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct leaf { char *x; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

void touch(struct mid *a, struct leaf *c, char *q)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*c) && a->b == c)
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*c) && a->b == cerastes_old(a->b) && (a->b == NULL || a->b->x == cerastes_old(a->b->x)) && c->x == q);

int use(struct mid *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && a->b != NULL)
    CERASTES_ENSURES(r, cerastes_owns(*a) && r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  a->b->x = &x[1];
  touch(a, a->b, &y[0]);
  a->b->x = NULL;
  return 1;
}
