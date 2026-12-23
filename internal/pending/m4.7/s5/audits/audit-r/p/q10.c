#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) CERASTES_REQUIRES(x < INT_MAX) CERASTES_ENSURES(r, r == x + 1) { return x + 1; }
static int dec(int x) CERASTES_REQUIRES(x > INT_MIN) CERASTES_ENSURES(r, r == x - 1) { return x - 1; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static int run(unop *t, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n) && all_set(0, t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  return t[0](1);
}
int main(void) { unop t[2] = {inc, dec}; return run(t, 2); }
