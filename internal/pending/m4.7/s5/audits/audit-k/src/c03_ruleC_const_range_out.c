// probe c03_ruleC_const_range_out
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
int lookup3(unop const *c, int n)
    CERASTES_ENSURES(cerastes_reads_range(c, n));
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
