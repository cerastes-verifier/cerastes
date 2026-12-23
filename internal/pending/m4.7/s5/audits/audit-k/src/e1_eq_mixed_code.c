// probe e1_eq_mixed_code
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

static int e1_right(void)
{
  unop m[2] = {inc, dec};
  unop *w = m;
  unop const *p = w;
  CERASTES_CHECK(p == w);
  return 0;
}
static int e1_wrong(void)
{
  unop m[2] = {inc, dec};
  unop *w = m;
  unop const *p = w;
  CERASTES_CHECK(p != w); // WRONG
  return 0;
}
static int e1_wrong2(void)
{
  unop m[2] = {inc, dec};
  unop n[2] = {inc, dec};
  unop *w = m;
  unop const *p = n;
  CERASTES_CHECK(p == w); // WRONG
  return 0;
}
static int e1_cond_wrong(int c)
{
  unop m[2] = {inc, dec};
  unop n[2] = {dec, inc};
  unop *w = m;
  unop const *q = n;
  unop const *p = c ? w : q;
  CERASTES_CHECK(p[0] == inc); // WRONG
  return 0;
}
static int e1_cond_right(int c)
{
  unop m[2] = {inc, dec};
  unop n[2] = {dec, inc};
  unop *w = m;
  unop const *q = n;
  unop const *p = c ? w : q;
  CERASTES_CHECK(p[0] != NULL);
  return p[0] != NULL ? p[0](c) : 0;
}
int main(void) { return e1_right() == e1_wrong() && e1_wrong2() == e1_cond_wrong(1) && e1_cond_right(0) == 0; }
