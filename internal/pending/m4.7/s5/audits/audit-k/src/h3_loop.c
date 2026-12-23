// probe h3_loop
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

static int h3_right(int x)
{
  int r = x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    r = run(table, 2, i, r);
    i += 1;
  }
  unop const *p = table;
  CERASTES_CHECK(p[0] == inc);
  return r;
}
static int h3_wrong(int x)
{
  int r = x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    r = run(table, 2, i, r);
    i += 1;
  }
  unop const *p = table;
  CERASTES_CHECK(p[0] == dec); // WRONG
  return r;
}
static int h3_ptr_right(int x)
{
  unop const *p = table;
  int r = x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    r = run(p, 2, i, r);
    if (p[i] != NULL) { r = p[i](r); }
    i += 1;
  }
  CERASTES_CHECK(p[1] == dec);
  return r;
}
static int h3_ptr_wrong(int x)
{
  unop const *p = table;
  int r = x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    r = run(p, 2, i, r);
    i += 1;
  }
  CERASTES_CHECK(p[1] == inc); // WRONG
  return r;
}
static int h3_ptr_moved_wrong(int x)
{
  unop const *p = table;
  int r = x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    p = other;
    i += 1;
  }
  CERASTES_CHECK(p[0] == inc); // WRONG
  return r;
}
int main(void) { return h3_right(1) + h3_wrong(1) + h3_ptr_right(1) + h3_ptr_wrong(1) + h3_ptr_moved_wrong(1); }
