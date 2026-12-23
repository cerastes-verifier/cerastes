// probe k09_cond_mut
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
static int g(int c, pos_fn **m, any_fn *const *a) CERASTES_REQUIRES(cerastes_reads_range(m, 2) && cerastes_reads_range(a, 2)) CERASTES_ENSURES(cerastes_reads_range(m, 2) && cerastes_reads_range(a, 2)) { any_fn *const *p = c ? a : m; return p[0] != NULL ? p[0](-1) : 0; }
int main(void) { pos_fn *m[2] = {need, need}; return g(0, m, atab) + run_pos(ptab) + run_any(atab); }
