// probe c10_result_baseline
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);
typedef int unop(int x);
unop **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
first_fn **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static first_fn *s;
  return &s;
}
int use(void)
{
  int (**p)(int) = lookup();
  return *p != NULL;
}
