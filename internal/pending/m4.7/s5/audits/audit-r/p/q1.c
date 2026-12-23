#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static int run(unop *t, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n) && cerastes_forall(all_set, t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  CERASTES_CHECK(0); // vacuity
  return t[0](1);
}
int main(void) { unop t[2] = {inc, dec}; return run(t, 2); }
