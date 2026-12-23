// probe t3w_contract_type_struct_wrong.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
struct ops { unop a; unop b; };
typedef int visit_fn(struct ops *t, int b)
    CERASTES_REQUIRES(b == 0 || cerastes_reads_range(t, 2))
    CERASTES_ENSURES(b == 0 || cerastes_reads_range(t, 2));
static int v1(struct ops *t, int b)
    CERASTES_REQUIRES(b == 0 || cerastes_reads_range(t, 2))
    CERASTES_ENSURES(b == 0 || cerastes_reads_range(t, 2))
{
  return b != 0 && t[0].a != NULL;
}
static int apply2(visit_fn *v)
    CERASTES_REQUIRES(v != NULL)
{
  struct ops o[2] = {{inc, dec}, {inc, dec}};
  int r = (v(o, 1) == 1) == (v(o, 1) == 2);
  CERASTES_CHECK(o[0].a == inc);
  CERASTES_CHECK(o[1].b == inc); // WRONG
  return r;
}
int main(void) { return apply2(v1); }
