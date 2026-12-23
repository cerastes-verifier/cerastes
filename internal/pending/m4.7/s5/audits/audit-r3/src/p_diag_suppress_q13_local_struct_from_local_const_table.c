// probe q13_local_struct_from_local_const_table.c
#pragma diag_suppress 144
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
struct S { unop *p; };
int main(void)
{
  unop const lt[2] = {inc, dec};
  struct S s = { lt };
  s.p[0] = dec;
  CERASTES_CHECK(lt[0] == inc); // WRONG if accepted
  return 0;
}
