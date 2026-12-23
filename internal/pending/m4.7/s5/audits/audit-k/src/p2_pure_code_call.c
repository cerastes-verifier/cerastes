// probe p2
// probe h1_twice
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
static unop const other[2] = {dec, inc};
static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  if (t[i] != NULL) { return t[i](x); }
  return x;
}
static int two(unop const *a, unop const *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  return a[0] != NULL && b[1] != NULL;
}
static int rd(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
CERASTES_PURE bool first_set(unop const *t) { return t[0] != NULL; }
static int g(unop const *t) CERASTES_REQUIRES(cerastes_reads_range(t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2)) { return first_set(t); }
int main(void) { return g(table) + rd(table); }
