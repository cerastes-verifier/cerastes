// probe h4_local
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

static int h4_across(int x)
{
  unop const *p = table;
  int r = run(table, 2, 0, x);
  CERASTES_CHECK(p[0] == inc);
  return r;
}
static int h4_across_wrong(int x)
{
  unop const *p = table;
  int r = run(table, 2, 0, x);
  CERASTES_CHECK(p[0] == dec); // WRONG
  return r;
}
static int h4_pick(int c)
{
  unop const *p = table;
  if (c) { p = other; }
  CERASTES_CHECK(p[0] != NULL);
  return 0;
}
static int h4_pick_wrong(int c)
{
  unop const *p = table;
  if (c) { p = other; }
  CERASTES_CHECK(p[0] == inc); // WRONG
  return 0;
}
static int h4_ne(void)
{
  unop const *p = table;
  unop const *q = other;
  CERASTES_CHECK(p != q);
  return 0;
}
static int h4_eq_wrong(void)
{
  unop const *p = table;
  unop const *q = other;
  CERASTES_CHECK(p == q); // WRONG
  return 0;
}
static int h4_eq_param_wrong(unop const *a, unop const *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
{
  CERASTES_CHECK(a != b); // WRONG
  return 0;
}
static int h4_reassign_wrong(void)
{
  unop const *p = table;
  p = other;
  CERASTES_CHECK(p[0] == inc); // WRONG
  return 0;
}
static int h4_step_wrong(void)
{
  unop const *p = table;
  p += 2;
  return *p != NULL; // WRONG
}
static int h4_step_neg_wrong(int i) CERASTES_REQUIRES(i == -1)
{
  unop const *p = table;
  return p[i] != NULL; // WRONG
}
static int h4_scope_wrong(void)
{
  unop const *p = table;
  {
    unop const t[2] = {dec, inc};
    p = t;
    CERASTES_CHECK(p[0] == dec);
  }
  return p[0] != NULL; // WRONG
}
int main(void)
{
  return h4_across(1) + h4_across_wrong(1) + h4_pick(1) + h4_pick_wrong(0) + h4_ne() + h4_eq_wrong() + h4_eq_param_wrong(table, table) + h4_reassign_wrong() +
         h4_step_wrong() + h4_step_neg_wrong(-1) + h4_scope_wrong();
}
