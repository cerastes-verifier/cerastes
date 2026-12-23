// probe g1_global_whole_two_lends.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop gt[2] = {inc, dec};
static int rdg(void)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(cerastes_reads(gt))
{
  return gt[0] != NULL;
}
int main(void)
{
  int r = rdg() == 1;
  int q = rdg() == 2;
  r = r == q;
  CERASTES_CHECK(gt[1] == dec);
  return r;
}
