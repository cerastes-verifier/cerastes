// probe o2e_two_lends_store_between.c
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  if (t[i] != NULL) { return t[i](x); }
  return x;
}
static int rd(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
static int three(int a, int b, int c) { return a == b && b == c; }
int main(void)
{
  unop t[2] = {inc, dec};
  unop *q = t;
  int r = three(rd(t), (q[1] = inc, 1), rd(t));
  CERASTES_CHECK(t[1] == inc);
  CERASTES_CHECK(t[0] == inc);
  return r;
}
