#include <cerastes.h>
#include <stddef.h>
struct leaf { char *x; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };
void look(struct mid *a CERASTES_NOT_INVALIDATING, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && a->b == n);
int use(struct mid *a, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && r == 0)
{
  look(a, n);
  return 1;
}
