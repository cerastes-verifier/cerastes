// probe h5_ext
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

static int h5_ext(void)
{
  int r = ext(table, 2);
  unop const *p = table;
  CERASTES_CHECK(p[0] == inc);
  return r;
}
static int h5_ext_wrong(void)
{
  int r = ext(table, 2);
  unop const *p = table;
  CERASTES_CHECK(p[0] == dec); // WRONG
  return r;
}
static int h5_ext_mut(void)
{
  unop m[2] = {inc, dec};
  int r = ext(m, 2);
  CERASTES_CHECK(m[0] == inc);
  return r;
}
static int h5_ext_mut_wrong(void)
{
  unop m[2] = {inc, dec};
  int r = ext(m, 2);
  CERASTES_CHECK(m[0] == dec); // WRONG
  return r;
}
static int h5_ext_long_wrong(void)
{
  return ext(table, 3); // WRONG
}
static int h5_ext_off_wrong(void)
{
  return ext(&table[1], 2); // WRONG
}
static int h5_ext_elem(void)
{
  return ext(&table[1], 1);
}
static int h5_ext_false(void)
{
  int r = ext(table, 2) + ext(other, 2);
  CERASTES_CHECK(r == 4242); // WRONG
  return r;
}
int main(void)
{
  return h5_ext() + h5_ext_wrong() + h5_ext_mut() + h5_ext_mut_wrong() + h5_ext_long_wrong() + h5_ext_off_wrong() + h5_ext_elem() + h5_ext_false();
}
