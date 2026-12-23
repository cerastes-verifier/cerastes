// probe c01_ruleC_const_out
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
int lookup2(unop const *c)
    CERASTES_ENSURES(cerastes_reads(*c));
unop *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static unop s;
  return &s;
}
int use(void)
{
  unop *p = where();
  return *p != NULL;
}
