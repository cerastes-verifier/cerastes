#include <cerastes.h>
#include <stdlib.h>
struct pair { char *a; char *b; };
CERASTES_PREDICATE bool nepair(struct pair *p)
{
  return cerastes_owns_block(p) && p->a != p->b;
}
int use(struct pair *p)
    CERASTES_REQUIRES(nepair(p))
    CERASTES_ENSURES(r, nepair(p) && r == 0);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct pair *p = (struct pair *)malloc(sizeof(struct pair));
  if (p == NULL) {
    abort();
  }
  p->a = &x[1];
  p->b = &y[0];
  CERASTES_FOLD(nepair(p));
  int t = use(p);
  CERASTES_UNFOLD(nepair(p));
  free(p);
  return t;
}
