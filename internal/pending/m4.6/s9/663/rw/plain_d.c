#include <cerastes.h>
#include <stddef.h>

void get(int **out, int *a, int n)
    CERASTES_REQUIRES(n >= 0 && n < 1000 && cerastes_owns(*out) && cerastes_owns(**out) && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*out) && cerastes_owns(**out) && cerastes_owns_range(a, n) && *out == a + n);

void f(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && n < 1000 && cerastes_owns_range(a, n))
{
  int cell = 0;
  int *q = &cell;
  get(&q, a, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && q == a + n && cerastes_owns(*q) && *q == *q)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
