// probe r01_elem_addr_arg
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
static int rd(unop const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL;
}
static int rd1(unop const *c)
    CERASTES_REQUIRES(cerastes_reads(*c))
    CERASTES_ENSURES(cerastes_reads(*c))
{
  return *c != NULL;
}

static int r01_right(void)
{
  int a = rd1(&table[1]);
  unop const *p = &table[1];
  CERASTES_CHECK(p[0] == dec);
  return a;
}
static int r01_wrong(void)
{
  unop const *p = &table[1];
  CERASTES_CHECK(p[0] == inc); // WRONG
  return 0;
}
static int r01_oob_wrong(void)
{
  unop const *p = &table[1];
  return p[1] != NULL; // WRONG
}
static int r01_range_wrong(void)
{
  return rd(&table[1]); // WRONG
}
int main(void) { return (r01_right() == 1) && (r01_wrong() == 1) && (r01_oob_wrong() == 1) && (r01_range_wrong() == 1) && (ext(other, 2) == 1); }
