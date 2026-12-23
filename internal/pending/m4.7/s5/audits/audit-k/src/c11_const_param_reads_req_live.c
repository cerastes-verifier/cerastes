// probe c11_const_param_reads_req_live
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);
typedef int unop(int x);
int lookup(unop *const *c)
    CERASTES_REQUIRES(c != NULL)
    CERASTES_ENSURES(cerastes_reads(*c));
first_fn **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static first_fn *s;
  return &s;
}
int use(void)
{
  unop *cell = NULL;
  int a = lookup(&cell);
  first_fn **p = where();
  return a + (*p != NULL);
}
