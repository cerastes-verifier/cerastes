// probe k13_forall_arg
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
CERASTES_PURE bool all_set(int i, any_fn *const *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static int q(pos_fn *const *t) CERASTES_REQUIRES(cerastes_reads_range(t, 2) && cerastes_forall(all_set, t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2)) { return t[0](1); }
int main(void) { return q(ptab) + run_pos(ptab) + run_any(atab); }
