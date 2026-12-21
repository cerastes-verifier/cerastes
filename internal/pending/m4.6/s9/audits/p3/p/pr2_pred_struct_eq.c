#include <cerastes.h>
#include <stdlib.h>
struct pair { char *a; char *b; };
CERASTES_PREDICATE bool eqpair(struct pair *p)
{
  return cerastes_owns_block(p) && p->a == p->b;
}
void chk(struct pair *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(eqpair(p));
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
  chk(p);
  CERASTES_UNFOLD(eqpair(p));
  free(p);
  return 1;
}
