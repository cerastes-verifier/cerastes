// probe t2w_contract_type_mut_wrong.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
typedef int visit_fn(unop *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2));
static int v1(unop *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
static int apply2(visit_fn *v)
    CERASTES_REQUIRES(v != NULL)
{
  unop a[2] = {inc, dec};
  int r = (v(a) == 1) == (v(a) == 2);
  CERASTES_CHECK(a[1] == inc); // WRONG
  return r;
}
int main(void) { return apply2(v1); }
