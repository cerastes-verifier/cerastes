#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop t[], int n) { return !(0 <= i && i < n) || t[i] != NULL; }
static int run(unop t[], int n) CERASTES_REQUIRES(n > 1 && cerastes_reads_range(t, n) && cerastes_forall(all_set, t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  return t[1](1);
}
int main(void)
{
  unop a[2] = {inc, NULL};
  return run(a, 2); // wrong: a[1] is null
}
