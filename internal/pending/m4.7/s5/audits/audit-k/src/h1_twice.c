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
int ext(unop const *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));

static int h1_right(int i) CERASTES_REQUIRES(0 <= i && i < 2)
{
  int r = two(table, table);
  unop const *p = table;
  CERASTES_CHECK(p[1] == dec);
  return r + (p[i] != NULL);
}
static int h1_wrong(void)
{
  int r = two(table, table);
  unop const *p = table;
  CERASTES_CHECK(p[1] == inc); // WRONG
  return r;
}
static int h1_false(void)
{
  int r = two(table, table);
  CERASTES_CHECK(r == 12345); // WRONG
  return r;
}
static int h1_two_other(void)
{
  int r = two(table, other);
  r += two(other, &table[0]);
  CERASTES_CHECK(r == 12345); // WRONG
  return r;
}
int main(void) { return h1_right(1) + h1_wrong() + h1_false() + h1_two_other(); }
