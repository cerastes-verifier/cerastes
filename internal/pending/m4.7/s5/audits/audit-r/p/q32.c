#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool same_at(int i, unop *t, int j) { return i != 0 || t[i] == t[j]; }
static int run(unop *t, int n) CERASTES_REQUIRES(n > 1 && cerastes_reads_range(t, n) && t[1] != NULL && cerastes_forall(same_at, t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  return t[0](1);
}
int main(void)
{
  unop a[2] = {NULL, inc};
  return run(a, 2); // wrong: a[0] != a[1]
}
