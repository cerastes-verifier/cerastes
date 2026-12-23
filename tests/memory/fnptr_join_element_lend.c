// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit M S1 (p8b_ok.c; expectations from the auditor's c23 observations on the merge commit b0b4fb58, c++20 not observed): an element of a heap array lent to a contract type in a loop beside a maybe-null range
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void set_fn(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 1);

void set1(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 1)
{
  *x = 1;
}

int f(set_fn *s, int *a, int m, int n)
    CERASTES_REQUIRES(s != NULL && 0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    s(&p[i]);
    CERASTES_CHECK(p[i] == 1);
    if (a != NULL && i < m) { a[i] = 2; }
    i++;
  }
  free(p);
  
  return 0;
}

int use(void)
{
  return f(set1, NULL, 0, 3);
}
