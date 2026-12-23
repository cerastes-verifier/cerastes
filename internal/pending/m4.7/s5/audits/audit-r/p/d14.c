#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) CERASTES_ENSURES(r, r > 0) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static int call4(pos_fn *m[2][2]) CERASTES_REQUIRES(cerastes_reads_range(m, 2) && m[0][0] != NULL) CERASTES_ENSURES(r, cerastes_reads_range(m, 2) && r > 0) { return m[0][0](1); }
int main(void)
{
  any_fn *m2[2][2] = {{zero, zero}, {zero, zero}};
  return call4(m2);
}
