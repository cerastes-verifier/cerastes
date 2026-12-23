#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static unop gt[2];
static int run(void) CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(all_set, gt, 2)) CERASTES_ENSURES(cerastes_reads(gt))
{
  return gt[1](1);
}
int main(void)
{
  gt[0] = inc;
  return run(); // wrong: gt[1] is null
}
