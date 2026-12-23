// probe h2_callee_names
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
int ext(unop const *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));

static int names(int i) CERASTES_REQUIRES(0 <= i && i < 2) { return table[i] != NULL; }
static int outer(unop const *t, int i)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= i && i < 2)
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return names(i) + (t[i] != NULL);
}
static int h2_other(void)
{
  int r = outer(other, 1);
  CERASTES_CHECK(r == 777); // WRONG
  return r;
}
int main(void)
{
  int r = outer(table, 1); // WRONG (permission expected: callee holds the table and receives it)
  CERASTES_CHECK(r == 777);
  return r + h2_other();
}
