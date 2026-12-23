// probe k08c_mutable_assign_add_const
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x)
    CERASTES_REQUIRES(x > 0);
typedef int any_fn(int x);
static int id(int x) { return x; }
static int need(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}
static pos_fn *const ptab[2] = {need, need};
static any_fn *const atab[2] = {id, id};
static int run_any(any_fn *const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL ? t[0](-1) : 0;
}
static int run_pos(pos_fn *const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL ? t[0](1) : 0;
}
static int g(pos_fn **m) CERASTES_REQUIRES(cerastes_reads_range(m, 2)) CERASTES_ENSURES(cerastes_reads_range(m, 2)) { any_fn *const *p = atab; p = m; return p[0] != NULL ? p[0](-1) : 0; }
int main(void) { pos_fn *m[2] = {need, need}; return g(m) + run_pos(ptab) + run_any(atab); }
