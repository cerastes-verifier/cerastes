// probe e3_forall_add_const_arg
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
CERASTES_PURE bool all_set(int i, unop const *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static int g(unop *t, int x) CERASTES_REQUIRES(cerastes_reads_range(t, 2) && cerastes_forall(all_set, t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2)) { return t[1](x); }
static int e3_wrong(int x) { unop m[2] = {inc, NULL}; return g(m, x); } // WRONG
int main(void) { unop m[2] = {inc, dec}; return g(m, 1) == e3_wrong(1); }
