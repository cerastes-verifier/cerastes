#include <cerastes.h>
#include <stddef.h>
void sinki(int *)
{
  (void)0;
}
void f(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    sinki(q);
    q = &p[i];
    i = i + 1;
  }
}
