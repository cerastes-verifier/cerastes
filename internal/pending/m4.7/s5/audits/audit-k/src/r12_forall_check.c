// probe r12_forall_check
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

static unop const holed[2] = {inc, NULL};
CERASTES_PURE bool all_set(int i, unop const *t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}
static int need_all(unop const *t, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= i && i < 2 && cerastes_forall(all_set, t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[i](x);
}
static int r12_right(int x)
{
  return need_all(table, 1, x);
}
static int r12_wrong(int x)
{
  return need_all(holed, 1, x); // WRONG
}
static int r12_local_wrong(int x)
{
  unop const h[2] = {inc, NULL};
  unop const *p = h;
  return need_all(p, 0, x); // WRONG
}
int main(void) { return (r12_right(1) == 1) && (r12_wrong(1) == 1) && (r12_local_wrong(1) == 1); }
