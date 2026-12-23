// probe l2k: two function types, an int range, a loop with an invariant, a guarded atom, a declared-only callee
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
typedef int (*binop)(int, int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static int fst(int x, int y) { (void)y; return x; }
static unop const table[2] = {inc, dec};
static binop const btable[2] = {fst, fst};
static int rd(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
static int rd2(binop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
int ext_rd(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2));
static int cnt(unop const *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    if (t[i] != NULL) { c = c + 1; }
    i = i + 1;
  }
  return c;
}
static int sum0(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  return a[0] == 0;
}
static int grd(unop const *t, int b)
    CERASTES_REQUIRES(b == 0 || cerastes_reads_range(t, 2))
    CERASTES_ENSURES(b == 0 || cerastes_reads_range(t, 2))
{
  return b;
}
int main(void)
{
  int a[2] = {0, 1};
  int r = (rd(table) == 1) == ((rd2(btable) == 2) == (ext_rd(table) == cnt(table, 2)));
  return r == sum0(a, 2) + grd(table, 1);
}
