#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static int call1(pos_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(r, r > 0) { return t[0](1); }
int main(void)
{
  any_fn *m2[2][2] = {{zero, zero}, {zero, zero}};
  return call1(m2[1]);
}
