// audit B probe: question 343 through Part B (a stepped structure pointer returned or passed on)
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int use(struct P *q)
    CERASTES_REQUIRES(q != NULL)
    CERASTES_ENSURES(r, r == 0);

struct P *ret_step(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  p += 2;
  return p;
}

int pass_step(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  p++;
  p++;
  return use(p);
}
