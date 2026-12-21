#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>
struct pair { char *a; char *b; };
CERASTES_PREDICATE bool pairp(struct pair *p)
{
  return cerastes_owns_block(p);
}
CERASTES_PURE bool same(struct pair *p)
    CERASTES_REQUIRES(pairp(p))
{
  return cerastes_unfolding(pairp(p), p->a == p->b);
}
void chk(struct pair *p)
    CERASTES_REQUIRES(pairp(p))
    CERASTES_ENSURES(pairp(p) && same(p));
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
  CERASTES_FOLD(pairp(p));
  chk(p);
  CERASTES_UNFOLD(pairp(p));
  free(p);
  return 1;
}
