// probe t1w_contract_type_wrong.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
typedef int visit_fn(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2));
static int v1(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
static int apply2(visit_fn *v)
    CERASTES_REQUIRES(v != NULL)
{
  int r = (v(table) == 1) == (v(table) == 2);
  unop const *p = table;
  CERASTES_CHECK(p[1] == inc); // WRONG
  return r;
}
int main(void) { return apply2(v1); }
