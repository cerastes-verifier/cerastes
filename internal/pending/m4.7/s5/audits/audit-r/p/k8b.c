#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static int call(pos_fn *t[][2]) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0][0] != NULL) CERASTES_ENSURES(r, r > 0);
static int call(any_fn *t[][2]) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0][0] != NULL) CERASTES_ENSURES(r, r > 0)
{
  return t[0][0](1);
}
int main(void)
{
  pos_fn *t1[1][2] = {{one, one}};
  return call(t1);
}
