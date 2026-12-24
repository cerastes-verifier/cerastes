#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
typedef void visit_fn(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

static void look(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1))
{
  if (t[0] != NULL)
  {
    int y = t[0](0);
  }
}
static int again(int x)
{
  visit_fn *v = look;
  unop_fn *h[1] = {again};
  v(h);
  return x;
}
int use(int x) { unop_fn *h[1] = {again}; return h[0](x); }
