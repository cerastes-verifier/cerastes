#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
CERASTES_PURE bool all_set(int i, unop *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
void scramble(unop *t, int n) CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(t, n)) CERASTES_ENSURES(cerastes_owns_range(t, n));
static void work(unop *t, int n) CERASTES_REQUIRES(n > 0 && cerastes_owns_range(t, n) && cerastes_forall(all_set, t, n)) CERASTES_ENSURES(cerastes_owns_range(t, n) && cerastes_forall(all_set, t, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(all_set, t, n))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    scramble(t, n); // wrong: the invariant is lost
    i++;
  }
}
int main(void) { unop t[2] = {inc, dec}; work(t, 2); return t[1](1); }
