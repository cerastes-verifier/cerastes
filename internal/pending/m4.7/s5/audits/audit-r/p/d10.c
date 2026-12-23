#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
CERASTES_PURE bool all_pos(int i, pos_fn **t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static int run(any_fn **t, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n) && cerastes_forall(all_pos, t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n)) { return t[0](1); }
int main(void)
{
  any_fn *t2[2] = {zero, zero};
  return run(t2, 2);
}
